"""Pack an installed x64 SDK into a platform-specific ctypes wheel."""
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

root = Path(__file__).resolve().parents[2]
version = (root / "VERSION").read_text().strip()
rid = sys.argv[1]
tag, folder, filename = {
    "win-x64": ("win_amd64", "bin", "{}.dll"),
    "linux-x64": ("linux_x86_64", "lib", "lib{}.so"),
}[rid]
output = root / "dist/python"
output.mkdir(parents=True, exist_ok=True)
with tempfile.TemporaryDirectory() as staging:
    stage = Path(staging)
    package = stage / "toolpath"
    native = package / "native"
    native.mkdir(parents=True)
    shutil.copy(root / "bindings/python/toolpath/__init__.py", package)
    for name in "Geometry CollisionChecker ToolpathGenerator PathOptimizer RoboticsSolver MachineSolver PostProcessor PluginManager".split():
        shutil.copy(root / "dist" / rid / folder / filename.format(name), native)
    metadata = stage / f"toolpath-{version}.dist-info"
    metadata.mkdir()
    (metadata / "METADATA").write_text(
        f"Metadata-Version: 2.1\nName: toolpath\nVersion: {version}\nRequires-Python: >=3.9\n\n")
    (metadata / "WHEEL").write_text(
        f"Wheel-Version: 1.0\nGenerator: toolpath\nRoot-Is-Purelib: false\nTag: py3-none-{tag}\n")
    subprocess.run([sys.executable, "-m", "wheel", "pack", staging, "-d", str(output)], check=True)
