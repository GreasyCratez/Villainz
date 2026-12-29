"""Run from anywhere with SDK 1.2, Pillow, NumPy and Zig. The normal build uses stock tools/build.py.
The panel plates in tools/chassis/ are baked art (tools/panel_paint.py, then Blender: tools/render_plates.py); this never
runs Blender.
Order: parameter contract -> programs -> engine probe -> native build (parameter list) -> skin -> logo check -> tile ->
native + arm32 + arm64 -> host_sim -> preset report -> previews."""
import os
import shutil
import subprocess
import sys
from pathlib import Path

root = Path(__file__).resolve().parents[1]
os.chdir(root)
sdk = Path(os.environ.get('MPC_SDK', root.parents[1])).resolve()
hand = Path(os.environ.get('GC_HANDBOOK', sdk / 'plugins/GreasyCratez-Handbook'))
py = sys.executable
os.environ['PYTHONUTF8'] = '1'


def run(*args, log=None):
    print('>', *args, flush=True)
    r = subprocess.run(args, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    text = r.stdout.decode(errors='replace')
    print(text, flush=True)
    if log:
        Path('build/' + log).write_text(text, encoding='utf8')
    r.check_returncode()
    return text


def main():
    ext = '.exe' if os.name == 'nt' else ''
    dll = 'build/native/villainz.' + ('dll' if ext else 'dylib' if sys.platform == 'darwin' else 'so')
    sim = sdk / '.sdk-tools' / ('host_sim' + ext)
    report = sdk / '.sdk-tools' / ('preset_report_check' + ext)
    Path('build').mkdir(exist_ok=True)
    builder = str(sdk / 'tools/build.py')
    if '--no-gen' not in sys.argv:      # --no-gen: leave src/ and plugin.json untouched
        run(py, 'tools/spec.py')
        run(py, 'tools/bank.py')
    run(py, 'tools/probe.py', *(['--wav'] if '--wav' in sys.argv else []), log='probe.log')
    Path('build/show.tsv').write_text(subprocess.check_output([str(root / 'build' / ('probe' + ext)), 'show'])
                                      .decode('utf8', 'replace').replace('\r\n', '\n').rsplit('ok\n', 1)[0], encoding='utf8')
    shutil.rmtree('skins', ignore_errors=True)
    run(py, builder, str(root), '--target', 'native', log='native.log')
    run(py, 'tools/make_skin.py', 'build/params.json', 'skins', '--preview', 'docs/skin-preview', log='skin.log')
    run(py, str(hand / 'tools/logo_check.py'), str(root), log='logo.log')
    run(py, str(sdk / 'tools/make_tile.py'), str(root), '--background', 'build/tile_art.png', '--dim', '0.12', '--blur', '0',
        '--accent', '#2f62c8', '--preview', 'build/grid.png')
    run(py, builder, str(root), log='sdk.log')
    run(str(sim), dll, 'test', '--wav', 'build/test.wav', log='host.log')
    run(str(report), dll, log='preset.log')
    run(py, str(sdk / 'tools/preview_ui.py'), str(root), log='preview.log')
    dest = root / 'docs/skin-preview/sdk'
    dest.mkdir(exist_ok=True, parents=True)   # the SDK's own render of the skin files
    for path in Path('build/preview').glob('TUI*.png'):
        shutil.copy(path, dest)
    print("Villainz standalone build and tests complete")


if __name__ == '__main__':
    main()
