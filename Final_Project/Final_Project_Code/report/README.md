# Pico Sports final report

Edit `index.html` for content and `styles.css` for appearance. Add assets directly
in `report/`; the submission uses a flat directory with relative local links.
Use alphanumeric/underscore basenames with normal extensions and matching case.
The report uses the bundled VT323 font and needs no build step to read.

## Preview

Open `index.html` directly for text and images. For the YouTube embed, preview
through HTTP from the project directory:

```sh
python3 -m http.server 8765 --bind 127.0.0.1 --directory report
```

Open http://127.0.0.1:8765/. YouTube and external references need Internet access.
The page also links directly to the video.

## Package

From the project directory on macOS:

```sh
python3 tools/package_report.py
```

On Windows:

```powershell
& ./.venv/Scripts/python.exe tools/package_report.py
```

The script regenerates sanitized, commented source listings and produces:

- `build_report/kab472_ryt5/index.html`
- `build_report/kab472_ryt5.zip`

It checks local links, anchors, filename case, and CSS assets. The ZIP contains
one `kab472_ryt5` directory. Git metadata, private hotspot configuration, audio
binaries, and video files are excluded. The internal completion checklist,
drafting fragment, regression snapshot, and unused video thumbnail are also
excluded. Original code and font license notices remain in the package.

Photographs are resized to at most 1600 pixels on the longest edge. The report
includes the team's confirmed gameplay observations and publication permissions.
Unverified audio rights remain identified in the intellectual-property section.
`completion_checklist.html` is a local handoff document, not part of the website
submitted for hosting.

## Final submission

Follow the Canvas final-webpage assignment and the course report instructions:
https://vanhunteradams.com/Pico/CourseMaterials/Final_Project.html

1. Rebuild the ZIP after the final edit.
2. Extract it on your partner's computer. Check pictures, diagrams, navigation,
   source listings, and YouTube playback. Check another browser/OS if available.
3. Upload the ZIP itself, not a hosted-site link, to the assignment's Box folder:
   https://cornell.box.com/s/3zlivpgjd2smgi7ztul3x3c8o8otamvg
4. Confirm that the upload succeeded.

The script's structural checks do not replace the cross-computer visual check.
