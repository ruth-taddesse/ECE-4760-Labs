# Pico Sports report draft

Open `index.html` directly in a browser. There are no dependencies or build steps.
For an auto-refreshing preview, open this folder with VS Code Live Server.

## Collaborating

- Edit the report text in `index.html`; sections have descriptive IDs and comments.
- Keep each bullet/paragraph on its own line to make Git diffs and merges readable.
- Assign different sections to different authors and commit small changes.
- Edit appearance in `styles.css`; `report.js` only highlights the current section.
- Put new photos, diagrams, source archives, and other assets in this folder. Use
  relative links and alphanumeric/underscore basenames with normal extensions.
- Replace orange ADD notes with verified content. Report outline bullets are
  prompts, not a claim that a requirement has been completed.
- Permission options are deliberately undecided. The team must keep exactly one
  statement from each pair in Appendix A before submitting.

## Typography

Headings use the bundled VT323 font by Peter Hull under the SIL Open Font
License (`font_license.txt`). Body text uses the system sans-serif stack.
The font loads locally, including when the report is opened without a server.

## Images and facts

Gameplay PNGs were copied from `build/bowling_ui/monitor_16x9/`. They are
native-renderer desktop previews, not photographs of hardware. To update them,
run `python3 tests/preview_bowling.py` from the repository root, then copy:

- `07_ball_rolling.png` to `bowling.png`
- `35_basketball_flying.png` to `basketball.png`
- `39_cup_pong_flying.png` to `cup_pong.png`
- `20_tuning_result.png` to `tuning.png`

Technical outline content was informed by the repository README, hardware and
controls documentation, menu/rendering code, classifier, and trained model.
The current header uses the wireless target model; do not present the historical
49-trial evaluation as the final wireless model result. No bench measurements
or successful regression runs are asserted by this draft.

## Course requirements

https://vanhunteradams.com/Pico/CourseMaterials/Final_Project.html

The draft covers introduction, high-level design, program/hardware design
(including unsuccessful approaches, attribution, and AI use), results,
conclusions, Appendix A permissions, source/schematic/contribution appendices,
and references. The parts/cost outline is extra supporting material.

Before delivery, finish the content and evidence, include source listings and
schematics, check all links, copy this folder under the concatenated team
NetIDs, ZIP it, and test the extracted folder on a teammate's computer before
uploading to the course's Cornell Box link. The report's internal assets are
self-contained; external reference links need an Internet connection.
