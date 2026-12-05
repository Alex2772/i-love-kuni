# Арт: гонка (миниигра `kn::race`)

Текстуры 3D-гонки, которую чел из чата написал сам (`story/src/story/03_memory/03_race/Race.cpp`): дорога, космос вокруг, раскраска
карта. Не панели: их рисует `kn::ui::RaceView` на геометрии, поэтому без персонажей, без текста и размером в степень
двойки (WebGL 1 повторяет и mip-мапит только такие). Стиль — простенькая инди-игра «в аниме-космосе», не стиль манги.

## Общее

- define FLAT: Flat game texture for a simple indie 3D racing game, seen straight on, evenly lit, no perspective, no shadows of objects, no vignette. No text, no letters, no numbers, no logos, no watermark, no frame.

### road
Полотно трассы, тайлится по длине (низ стыкуется с верхом): космический трамплин.
- gen: text, 1024x1024
- time: none
- prompt: {FLAT} A seamlessly tiling square texture of a futuristic space race track road surface seen from directly above, the track running from the bottom to the top of the image: smooth dark violet-navy metal panels with a fine hexagon pattern, glowing cyan neon lane edge stripes running straight up along both the left and the right border, a row of glowing magenta chevron arrows pointing up in the middle like a booster ramp, thin panel seams across. The top edge continues seamlessly into the bottom edge. Anime sci-fi style, clean cel-shaded look.
- shows: полотно дороги, неоновые края, стрелки вперёд

### sky
Космос вокруг трассы: эквиректангулярная панорама 2:1 (горизонт посередине).
- gen: text, 2048x1024
- time: none
- prompt: {FLAT} An equirectangular 360 degree panorama environment map of outer space in a simple anime style, 2:1, horizon exactly in the middle: deep indigo and violet starry space, a big soft pink-and-cyan nebula across the middle band, a large ringed planet with pastel stripes on the left half, a small crescent moon and scattered big four-pointed sparkle stars, many tiny stars. The left edge continues seamlessly into the right edge. Simplified flat cel-shaded colours, smooth gradients, cute and dreamy.
- shows: звёзды, туманность, планета с кольцами

### kart
Раскраска карта, вид строго сверху, нос — вверху (боты тонируют её своим цветом).
- gen: text, 1024x1024
- time: none
- prompt: {FLAT} A top-down paint livery texture for a small racing go-kart body, the nose pointing to the top of the image, filling the whole square: glossy white base paint with bold racing stripes in cyan and hot pink running from the top to the bottom, a big star decal in the centre, sharp angular sponsor-free shapes along the left and right edges, small cat paw print decals. Clean anime cel-shaded game art, high contrast.
- shows: белая раскраска с полосами, звезда

### air
Маска непрозрачности колец воздушного кармана (`RaceView`, кольца за соперником): чёрно-белая, белое = видно. Полоса
тайлится по горизонтали (по кругу кольца), поперёк — толщина кольца. Сгенерена openrouter'ом как 21:9, потом обрезана по
полосе, сшита в бесшовную (последняя четверть растворена в первую) и сжата в 1024x256.
- gen: text, 1024x256
- time: none
- prompt: A black and white alpha map texture for a video game: a horizontal band of swirling wind / air turbulence, wispy streaks of white smoke flowing left to right on a pure black background. The band fills the middle of the image vertically and fades softly to pure black at the top and bottom edges. Seamlessly tileable horizontally (left edge continues into the right edge). Grayscale only, no color, no text, no objects, flat, high contrast soft wisps.
- shows: вихри воздуха
