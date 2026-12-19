// Kuni was here 😸
// --pre-js of the web build: saves live in IndexedDB.
//
// kn::saveDir() is /save. Before main() runs, /save is mounted as IDBFS and filled from IndexedDB; kn::persistSaves()
// (after every save) writes it back. A browser without IndexedDB (some private modes) still plays: the saves then last
// until the tab is closed.

Module.preRun = Module.preRun || [];
Module.preRun.push(function () {
    FS.mkdir('/save');
    try {
        FS.mount(IDBFS, { autoPersist: false }, '/save');
    } catch (e) {
        console.warn('saves: IndexedDB is not available, saves are kept until the tab is closed', e);
        return;
    }
    addRunDependency('kn-saves');
    FS.syncfs(true, function (err) {
        if (err) console.warn('saves: could not read IndexedDB', err);
        removeRunDependency('kn-saves');
    });
});

(function () {
    // several saves in a row (a slot + its thumbnail + settings) become one write; a write never overlaps another
    var busy = false;
    var again = false;
    function flush() {
        if (busy) {
            again = true;
            return;
        }
        busy = true;
        FS.syncfs(false, function (err) {
            if (err) console.warn('saves: could not write IndexedDB', err);
            busy = false;
            if (again) {
                again = false;
                flush();
            }
        });
    }
    var timer = null;
    Module.knPersistSaves = function () {
        if (timer !== null) return;
        timer = setTimeout(function () {
            timer = null;
            flush();
        }, 0);
    };
    // the tab is being closed or put into background (mobile): don't lose the last save
    window.addEventListener('pagehide', function () { Module.knPersistSaves(); });
    document.addEventListener('visibilitychange', function () {
        if (document.hidden) Module.knPersistSaves();
    });
})();

// The game's files (kn/Resources.h): the packs of data/ (data-img_ch1.zip, data-music_menu.zip..., Module.knDataPacks
// from index.html: CMakeLists.txt cuts data/ so that an update downloads the changed packs only) and extras.zip next to
// the page (cmake/Pack.cmake: stored ZIPs). To the engine the packs of data/ are one pack "data". Each is kept in Cache
// Storage and asked for anew on every start with If-None-Match/If-Modified-Since: 304, the copy is used;
// 200, the new one replaces it; no network, the copy is played. Where there is no Cache Storage or it keeps nothing
// (fetchPack), the page holds the packs itself. A Blob of Cache
// Storage lies on disk, and so does a slice of it: a picture is read from there when a page needs it
// (kn/ImageCache.cpp hands the slice to the browser's image decoder), the tab never holds the whole archive. The rest
// (music, sounds, fonts, layouts, translations) is copied into the in-memory /kn/data/ (/kn/extras/) before main():
// the engine reads it synchronously; a pack held by the page that has no art is let go after that. extras.zip may be
// absent. A cached pack the page no longer names (data.zip of the builds before the cut) is deleted.
Module.knPacks = (function () {
    var CACHE = 'kn-packs';
    var IMAGE = /\.(webp|png|jpg)$/;
    var SIZES = Module.knDataPacks || { data: 0 };   // pack -> its size, 0 if not known
    var DATA = Object.keys(SIZES);
    var packs = {};             // pack -> { blob, entries: Map(path -> { size, local, data }) }
    // what the engine sees: "data" (all of DATA) and "extras", each its packs in the order a file is looked for
    var groups = { data: DATA, extras: ['extras'] };
    var extrasOn = true;        // «Цензурировать наготу» turns it off (kn::res::setExtras)
    var progress = { done: {}, total: {} };

    function sum(o) { return Object.keys(o).reduce(function (a, k) { return a + o[k]; }, 0); }
    function report() {
        var total = sum(progress.total);
        if (total && Module.setStatus) Module.setStatus('Downloading data... (' + Math.min(sum(progress.done), total) + '/' + total + ')');
    }

    async function view(blob, from, to) { return new DataView(await blob.slice(from, to).arrayBuffer()); }

    // the central directory of a ZIP: path -> where its local header is
    async function directory(blob) {
        var tail = await view(blob, Math.max(0, blob.size - 22 - 0xffff), blob.size);
        var end = -1;
        for (var at = tail.byteLength - 22; at >= 0; --at) {
            if (tail.getUint32(at, true) === 0x06054b50) { end = at; break; }
        }
        if (end < 0) throw new Error('not a ZIP');
        var count = tail.getUint16(end + 10, true), size = tail.getUint32(end + 12, true), from = tail.getUint32(end + 16, true);
        var dir = await view(blob, from, from + size);
        var utf8 = new TextDecoder();
        var entries = new Map();
        for (var i = 0, at = 0; i < count; ++i) {
            if (dir.getUint32(at, true) !== 0x02014b50) throw new Error('broken ZIP directory');
            var nameLength = dir.getUint16(at + 28, true);
            var name = utf8.decode(new Uint8Array(dir.buffer, dir.byteOffset + at + 46, nameLength));
            var method = dir.getUint16(at + 10, true);
            var entry = { size: dir.getUint32(at + 24, true), local: dir.getUint32(at + 42, true), data: -1 };
            at += 46 + nameLength + dir.getUint16(at + 30, true) + dir.getUint16(at + 32, true);
            if (name.startsWith('./')) name = name.slice(2);
            if (!name || name.endsWith('/')) continue;
            if (method !== 0) throw new Error(name + ' is compressed: a pack must be stored (cmake/Pack.cmake)');
            entries.set(name, entry);
        }
        return entries;
    }

    var inMemory = [];   // the packs the page holds itself: they have no copy in Cache Storage
    var trusted = true;  // Cache Storage has kept every pack it was given so far

    // the pack into the cache; the Blob of the stored copy, or null if the cache kept it not
    async function store(cache, url, body, headers) {
        var stored = null, why = ' did not keep ';
        try {
            await cache.put(url, new Response(body, { headers: headers }));
            stored = await cache.match(url);
        } catch (e) {
            why = ' refused (' + e + ') ';
        }
        if (stored) return stored.blob();
        console.warn('packs: Cache Storage' + why + url);
        return null;
    }

    // the pack as a Blob: the cached copy if the server says it is the same or can't be reached; null if there is none
    async function fetchPack(name) {
        var url = name + '.zip';
        var cache = null;
        try {
            if (self.caches) cache = await caches.open(CACHE);   // https and localhost only
        } catch (e) {
            console.warn('packs: no Cache Storage, ' + url + ' is kept in memory', e);
        }
        var cached = cache ? await cache.match(url) : undefined;
        if (!cached && SIZES[name]) {
            // to be downloaded for sure: the bar counts it from the start, not once the server gets to it
            progress.total[name] = SIZES[name];
            progress.done[name] = 0;
        }
        var headers = {};
        if (cached) {
            var etag = cached.headers.get('ETag'), modified = cached.headers.get('Last-Modified');
            if (etag) headers['If-None-Match'] = etag;
            if (modified) headers['If-Modified-Since'] = modified;
        }
        var response;
        try {
            // no-store: the browser's HTTP cache neither answers nor keeps it, the copy is ours
            response = await fetch(url, { headers: headers, cache: 'no-store' });
        } catch (e) {
            if (cached) return cached.blob();   // offline: the copy of the last visit
            if (name === 'extras') return null;
            throw e;
        }
        if (response.status === 304 && cached) return cached.blob();
        if (!response.ok) {
            if (name === 'extras') {
                // not deployed (any more): the nudity of an old copy is not shown either
                if (cache && (response.status === 404 || response.status === 403)) await cache.delete(url);
                return null;
            }
            if (cached) return cached.blob();
            throw new Error(url + ': HTTP ' + response.status);
        }
        progress.total[name] = +response.headers.get('Content-Length') || SIZES[name] || 0;
        progress.done[name] = 0;
        var counted = response.body.pipeThrough(new TransformStream({
            transform: function (chunk, out) {
                progress.done[name] += chunk.byteLength;
                report();
                out.enqueue(chunk);
            },
        }));
        if (!cache || !trusted) {
            inMemory.push(name);
            return new Response(counted).blob();
        }
        // What the cache has of this pack (if anything) goes before the new one: the server said there is a newer pack.
        // And Safari drops every put() over a record whose body it can't read any more. The description of such a
        // record stays in the cache and match() and keys() show nothing of it; one is left behind when a body is lost,
        // and a private mode page after a reload has them all, the bodies having died with the page before. Deleted,
        // the record is out of the way.
        try {
            await cache.delete(url);
        } catch (e) {}
        // streamed to disk as it comes; the headers stay for the next start's If-None-Match
        var stored = await store(cache, url, counted, response.headers);
        if (stored) return stored;
        // The cache keeps nothing all the same (no space left, a browser without storage): the pack is fetched once
        // more and held by the page, the packs still downloading go to memory at once.
        trusted = false;
        inMemory.push(name);
        return (await fetch(url)).blob();
    }

    function find(path) {
        var order = extrasOn ? ['extras'].concat(DATA) : DATA;
        for (var i = 0; i < order.length; ++i) {
            var pack = packs[order[i]];
            var entry = pack && pack.entries.get(path);
            if (entry) return { pack: pack, entry: entry };
        }
        return null;
    }

    // the file as a Blob: a slice of the pack, nothing is read yet
    async function slice(pack, entry) {
        if (entry.data < 0) {
            var header = await view(pack.blob, entry.local, entry.local + 30);
            if (header.getUint32(0, true) !== 0x04034b50) throw new Error('broken ZIP entry');
            entry.data = entry.local + 30 + header.getUint16(26, true) + header.getUint16(28, true);
        }
        return pack.blob.slice(entry.data, entry.data + entry.size);
    }

    async function load(name) {
        var blob = await fetchPack(name);
        if (blob) packs[name] = { blob: blob, memory: inMemory.indexOf(name) >= 0, entries: await directory(blob) };
    }

    // started at once, in parallel with the .wasm; main() waits for it (preRun below)
    var ready = Promise.all(DATA.concat(['extras']).map(load)).then(function () {
        DATA.forEach(function (name) { if (!packs[name]) throw new Error(name + '.zip'); });
        if (!self.caches) return;
        // the art of the builds before the packs, picture by picture (kn-art): not used any more
        caches.delete('kn-art').catch(function () {});
        // packs of the older builds (data.zip before the cut, a folder gone from data/)
        var keep = DATA.concat(['extras']).map(function (name) { return new URL(name + '.zip', location.href).href; });
        caches.open(CACHE).then(function (cache) {
            return cache.keys().then(function (requests) {
                return Promise.all(requests.filter(function (r) { return keep.indexOf(r.url) < 0; })
                    .map(function (r) { return cache.delete(r); }));
            });
        }).catch(function () {});
    });

    // Only the art is read from a pack later (kn/ImageCache.cpp), the rest is copied here: a pack held by the page that
    // has no art is let go once its files are copied (the whole music otherwise).
    function copyToMemory() {
        var jobs = [];
        var letGo = [];
        Object.keys(packs).forEach(function (name) {
            var pack = packs[name];
            var group = name === 'extras' ? 'extras' : 'data';
            var art = false;
            pack.entries.forEach(function (entry, path) {
                if (IMAGE.test(path)) {
                    art = true;
                    return;
                }
                var file = '/kn/' + group + '/' + path;
                jobs.push(slice(pack, entry).then(function (blob) { return blob.arrayBuffer(); }).then(function (bytes) {
                    FS.mkdirTree(file.slice(0, file.lastIndexOf('/')));
                    FS.writeFile(file, new Uint8Array(bytes));
                }));
            });
            if (pack.memory && !art) letGo.push(pack);
        });
        return Promise.all(jobs).then(function () {
            letGo.forEach(function (pack) { pack.blob = null; });
        });
    }

    Module.preRun = Module.preRun || [];
    Module.preRun.push(function () {
        addRunDependency('kn-packs');
        ready.then(copyToMemory).then(function () {
            removeRunDependency('kn-packs');
        }, function (e) {
            console.error('packs:', e);
            abort('не удалось загрузить данные игры (' + e.message + '), проверьте интернет');
        });
    });

    return {
        loaded: function (group) { return groups[group].some(function (name) { return !!packs[name]; }); },
        contains: function (group, path) {
            return groups[group].some(function (name) { return !!(packs[name] && packs[name].entries.has(path)); });
        },
        setExtras: function (on) { extrasOn = on; },
        // the Blob of a file of the packs (extras first, unless turned off); rejects if there is none
        file: async function (path) {
            var found = find(path);
            if (!found) throw new Error('no game file ' + path);
            return slice(found.pack, found.entry);
        },
    };
})();
