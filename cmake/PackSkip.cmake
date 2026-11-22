# What a pack (cmake/Pack.cmake) leaves out of its folder, for paths relative to it: backups of retouched art (*~), Krita
# autosaves (*-autosave.kra) and dotfiles, which Krita writes them as («.kitchen_shirt_tail.webp-autosave.kra»). They are
# gitignored work files of the author, not the game's; engine/tests/ResourcesTest.cpp (packSkips) skips the same.
set(KN_PACK_SKIP "(~|-autosave\\.kra)$|(^|/)\\.")
