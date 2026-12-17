"""Build sanitized source appendices and a self-contained course submission ZIP."""
from pathlib import Path
from html import escape
from html.parser import HTMLParser
from urllib.parse import urlsplit, unquote
import json
import re
import shutil
import zipfile

ROOT = Path(__file__).resolve().parents[1]
REPORT = ROOT / 'report'
OUT = ROOT / 'build_report' / 'kab472_ryt5'

def page(title, body):
    return ('<!doctype html><html lang="en"><meta charset="utf-8">'
            '<meta name="viewport" content="width=device-width, initial-scale=1">'
            f'<title>{title} | Pico Sports</title><link rel="stylesheet" href="styles.css">'
            f'<main class="wrap"><p><a href="index.html">Back to report</a></p><h1>{title}</h1>{body}</main></html>')

def main():
    entries=[]
    allowed={'.c','.h','.pio','.py','.ps1','.cmake','.in'}
    sources=[]
    for folder in ('src','tools','tests','cmake'):
        sources.extend(p for p in (ROOT/folder).rglob('*') if p.is_file() and p.suffix in allowed
                       and '__pycache__' not in p.parts and p.name!='wifi_local.h')
    sources.extend(ROOT/p for p in ('CMakeLists.txt','pico_sdk_import.cmake'))
    for src in sorted(sources):
        relative=src.relative_to(ROOT).as_posix()
        name='source_'+re.sub(r'[^A-Za-z0-9_]','_',relative)+'.txt'
        text=src.read_text(encoding='utf-8-sig',errors='replace')
        # Publish a configurable direct-mode default, never local private credentials.
        if src.name=='wifi_config.h':
            text=re.sub(r'(#define SPORTS_WIFI_PASSWORD )"[^"]*"',r'\1"SET_YOUR_PASSWORD"',text)
        (REPORT/name).write_text(text,encoding='utf-8')
        entries.append(f'<details><summary>{escape(relative)}</summary><p><a href="{name}">Download listing</a></p><pre><code>{escape(text)}</code></pre></details>')
    (REPORT/'source_listings.html').write_text(page('Commented source',
        '<p>Snapshot of project code, excluding local credentials, audio binaries, SDK dependencies, and Git metadata. Original source paths are shown below. Text downloads retain comments and notices.</p>'+''.join(entries)),encoding='utf-8')
    checklist='''<p>Handoff for Ruth: finish the items below before submitting. Edit <code>report/index.html</code>, not the generated copy in <code>build_report</code>. Add assets to <code>report</code>, then rebuild the package.</p>
<h2>Already completed and confirmed</h2><ul>
<li>[x] Required report sections, equations, software details, development history, and AI-use discussion.</li>
<li>[x] Data collection and model-training walkthrough, tuning screenshot, parameter explanations, and IMU aiming limitations.</li>
<li>[x] High-level system, hardware, throw-lifecycle, and audio diagrams with editable XML.</li>
<li>[x] Audio component values and power/wiring verified by the team; grounded LDAC fix explained.</li>
<li>[x] Hotspot and antenna orientation improvement described as observed, without invented performance measurements.</li>
<li>[x] Team confirms no NDA was signed to obtain sample parts.</li>
<li>[x] Names, netIDs, contributions, both exact publication permissions, and final YouTube demo.</li>
<li>[x] Proposal budget included as the original $64 estimate, not actual spending.</li>
<li>[x] Scope-photo and new timing-measurement requests removed; internal regression-results discussion removed.</li></ul>
<h2>1. Complete the remaining report content</h2><ol>
<li><strong>Complete-system photograph:</strong> replace PHOTO TO ADD in the introduction. Show both Pico Ws, handheld IMU/joystick/red button, VGA display, DAC/audio connections, and power. Use an overview plus a close-up if labels would otherwise be unreadable. Add a descriptive caption and alt text; avoid visible hotspot passwords.</li>
<li><strong>Final play-session results:</strong> replace DEMO RESULTS TO ADD in Results. Identify which games were played, how many players actually participated, whether turn switching/scoring worked, and any recurring control or capture problems. Distinguish the supported five-player maximum from the number actually tested. Include counts only if recorded; a factual qualitative account is acceptable.</li>
<li><strong>Usability:</strong> explain whether a new user understood calibration, joystick navigation, holding/releasing the red button, and aiming. Mention instructions needed, grip sensitivity, and what remained confusing. If only the team tried it, say so rather than implying an external user study.</li>
<li><strong>Observed execution performance:</strong> add a short account of noticeable throw-to-animation delay, menu response, animation smoothness, and any flicker/tearing while graphics, Wi-Fi, and audio ran together. Describe what was seen; do not convert configured rates into measured performance. Hotspot reliability is already covered.</li>
<li><strong>Physical safety:</strong> check the final assembly against the safety paragraph. State which enclosure, wrist-retention, strain-relief, and power protections were actually present; do not imply proposed protections were built.</li></ol>
<h2>2. Review attribution and factual consistency</h2><ol>
<li>Review music/effect credits and permitted use, including audio audible in the demo. Publication permission from the team does not establish third-party audio rights. Keep the stated limitations if permissions are unknown.</li>
<li>Check both members' contribution descriptions and borrowed-code references for omissions. NDA confirmation and publication permissions are complete.</li>
<li>Keep the cost table labeled as the proposal estimate. Vendors are not supplied by the proposal. Add final purchases only if known; do not relabel Pico 2 W proposal prices as actual Pico W receipts.</li>
<li>Search for PHOTO TO ADD, DEMO RESULTS TO ADD, placeholder, and incomplete. Resolve outstanding placeholders and proofread captions, units, pin numbers, and image provenance. Keep legitimate limitations rather than deleting them to imply measurements exist.</li></ol>
<h2>3. Package and test the final submission</h2><ol>
<li>Use alphanumeric/underscore asset basenames with normal extensions, for example system_photo.jpg. Keep filename case identical to links. Resize large photos before adding them. Use YouTube embeds for extra video; do not include video files.</li>
<li>After editing diagram XML in draw.io, export the corresponding SVG to the same report filename; the website does not render XML automatically.</li>
<li>Run <code>&amp; ./.venv/Scripts/python.exe tools/package_report.py</code> from the project directory. This rebuilds source listings, checks local links, and updates <code>build_report/kab472_ryt5.zip</code>.</li>
<li>Extract the ZIP on Ruth's computer and open kab472_ryt5/index.html. Check images, readable diagrams, navigation, source downloads, and YouTube playback with Internet access. Test another browser or operating system if available. This cross-computer visual check has not yet been completed.</li>
<li>Confirm one top-level kab472_ryt5 folder, no hidden Git files, no private Wi-Fi credentials, and no video binaries. Use the newly rebuilt ZIP, not an older copy.</li>
<li>Upload the final ZIP to Hunter's Cornell Box submission link and confirm the upload succeeded. No upload has been performed by the assistant.</li></ol>
<p>No new scope captures or quantitative timing/range experiments are required by this handoff. Existing observations and configuration values must remain clearly distinguished.</p>'''
    (REPORT/'completion_checklist.html').write_text(page('Completion checklist',checklist),encoding='utf-8')
    # Rebuild only our named output folder; leave unrelated workspace files alone.
    OUT.mkdir(parents=True,exist_ok=True)
    assets=[p for p in REPORT.iterdir() if p.is_file() and p.suffix.lower() in {'.html','.css','.js','.png','.jpg','.jpeg','.svg','.ttf','.txt','.json','.xml'} and p.name not in {'report_content.html','test_results.json'}]
    names={p.name for p in assets}
    for old in OUT.iterdir():
        if old.is_file() and old.name not in names:old.unlink()
    for p in assets:
        if not re.fullmatch(r'[A-Za-z0-9_]+\.[A-Za-z0-9]+',p.name):raise ValueError(f'Unsafe filename: {p.name}')
        shutil.copyfile(p,OUT/p.name)
    validate(OUT)
    archive=OUT.parent/'kab472_ryt5.zip'
    with zipfile.ZipFile(archive,'w',zipfile.ZIP_DEFLATED) as z:
        for p in sorted(OUT.iterdir()):
            if p.is_file():z.write(p,'kab472_ryt5/'+p.name)
    print(f'Packaged {len(assets)} files: {archive} ({archive.stat().st_size:,} bytes)')

class Links(HTMLParser):
    def __init__(self):super().__init__();self.links=[];self.ids=set()
    def handle_starttag(self,tag,attrs):
        attrs=dict(attrs)
        if 'id' in attrs:
            if attrs['id'] in self.ids:raise ValueError('Duplicate ID: '+attrs['id'])
            self.ids.add(attrs['id'])
        for key in ('href','src'):
            if key in attrs:self.links.append(attrs[key])

def validate(folder):
    pages={}
    for p in folder.glob('*.html'):
        parser=Links();parser.feed(p.read_text(encoding='utf-8'));pages[p.name]=parser
    exact={p.name for p in folder.iterdir()}
    for filename,parser in pages.items():
        for link in parser.links:
            parts=urlsplit(link)
            if parts.scheme or parts.netloc:continue
            target=unquote(parts.path) or filename
            if target not in exact:raise ValueError(f'{filename}: missing/case-mismatched {link}')
            if parts.fragment and target in pages and parts.fragment not in pages[target].ids:
                raise ValueError(f'{filename}: missing anchor {link}')
    for css in folder.glob('*.css'):
        for link in re.findall(r'url\(["\']?([^\)"\']+)',css.read_text()):
            if link not in exact:raise ValueError('Missing CSS asset: '+link)
    for p in folder.iterdir():
        if p.name.startswith('.') or p.suffix.lower() in {'.mp4','.mov','.webm','.mp3','.adpcm'}:
            raise ValueError('Excluded submission asset: '+p.name)
    print('Validated local links, anchors, filename case, CSS assets, and excluded-file rules.')

if __name__=='__main__':main()
