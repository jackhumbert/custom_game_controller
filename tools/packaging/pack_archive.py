"""Pack src/wolvenkit/source/archive into custom_game_controller.archive with the WolvenKit CLI.

The CR2W files in source/archive/ (the joystick icon atlas and its textures) are the source of truth; the png and
afdesign files under source/raw/ are what they were made from, edited and imported in the WolvenKit GUI.

  python tools/packaging/pack_archive.py
  python tools/packaging/pack_archive.py --out build/archive/custom_game_controller.archive

Steps: pack source/archive/, unbundle the result and check it holds exactly those files, byte for byte.

The CLI is --cli, then WOLVENKIT_CLI, then %LOCALAPPDATA%/Programs/WolvenKit.Console/<version>/, downloaded from the
WolvenKit GitHub release when missing. It packs with the Kraken library it ships, so nothing of the game's is needed.
CMake runs this at build time when it has a CLI (CGC_WOLVENKIT_CLI) or is told to pack (CGC_PACK_ARCHIVE, on in CI).
"""

import argparse
import filecmp
import os
import shutil
import subprocess
import sys
import tempfile
import urllib.request
import zipfile
from pathlib import Path

WOLVENKIT_VERSION = "9.0.1"
ROOT = Path(__file__).resolve().parents[2]
SOURCE = ROOT / "src" / "wolvenkit" / "source" / "archive"
OUTPUT = ROOT / "src" / "wolvenkit" / "packed" / "archive" / "pc" / "mod" / "custom_game_controller.archive"


def find_cli(given: str | None = None) -> Path:
    env = given or os.environ.get("WOLVENKIT_CLI")
    if env:
        return Path(env)
    install = Path(os.environ["LOCALAPPDATA"]) / "Programs" / "WolvenKit.Console" / WOLVENKIT_VERSION
    exe = install / "WolvenKit.CLI.exe"
    if exe.exists():
        return exe
    url = (f"https://github.com/WolvenKit/WolvenKit/releases/download/{WOLVENKIT_VERSION}/"
           f"WolvenKit.Console-{WOLVENKIT_VERSION}.zip")
    print(f"downloading {url}")
    install.mkdir(parents=True, exist_ok=True)
    zip_path = install / "cli.zip"
    urllib.request.urlretrieve(url, zip_path)
    with zipfile.ZipFile(zip_path) as z:
        z.extractall(install)
    zip_path.unlink()
    return exe


def run(cli: Path, *args: str) -> None:
    # The CLI exits 0 with no output on some bad invocations, so the caller checks the result.
    result = subprocess.run([str(cli), *args, "-v", "Minimal"], capture_output=True, text=True)
    if result.returncode != 0 or "Error" in result.stdout:
        sys.exit(f"WolvenKit.CLI {' '.join(args)} failed ({result.returncode}):\n{result.stdout}{result.stderr}")


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--out", type=Path, default=OUTPUT, help="where to write the archive (default: src/wolvenkit/packed)")
    parser.add_argument("--cli", help="WolvenKit.CLI.exe (default: WOLVENKIT_CLI, else the pinned version, downloaded if missing)")
    args = parser.parse_args()

    cli = find_cli(args.cli)
    out = args.out.resolve()
    want = sorted(p.relative_to(SOURCE) for p in SOURCE.rglob("*") if p.is_file())
    if not want:
        sys.exit(f"nothing to pack in {SOURCE}")
    with tempfile.TemporaryDirectory() as tmp_str:
        tmp = Path(tmp_str)
        # pack names the archive after the input folder
        run(cli, "pack", str(SOURCE), "-o", str(tmp / "pack"))
        archive = tmp / "pack" / "archive.archive"
        if not archive.exists():
            sys.exit("pack produced no archive")

        unpacked = tmp / "verify"
        run(cli, "unbundle", str(archive), "-o", str(unpacked))
        got = sorted(p.relative_to(unpacked) for p in unpacked.rglob("*") if p.is_file())
        if want != got:
            sys.exit(f"archive file list mismatch:\n  missing {set(want) - set(got)}\n  extra {set(got) - set(want)}")
        bad = [p for p in want if not filecmp.cmp(SOURCE / p, unpacked / p, shallow=False)]
        if bad:
            sys.exit(f"archive content mismatch: {bad}")

        out.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(archive, out)
        print(f"packed {len(want)} files -> {out} ({out.stat().st_size} bytes)")


if __name__ == "__main__":
    main()
