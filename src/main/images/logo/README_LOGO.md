# Logo and icon assets

- **ico-*.png** (ico-16.png, ico-22.png, …, ico-1024.png) are the canonical multi-size icon images (e.g. generated from the SVG sources via `svg2png_tool`).
- **logo.ico** is built from these PNGs so it stays equal to the ico-*.png set (same image, multiple sizes in one .ico for Windows).

## Regenerating logo.ico

After changing any ico-*.png (or after generating them from the SVGs), regenerate the Windows icon:

```batch
regenerate_logo_ico.bat
```

Or manually:

```batch
cd png2ico_tool
dotnet run -- ".."
```

This overwrites `logo.ico` in this directory with an ICO that contains all present ico-*.png sizes.
