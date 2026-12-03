#!/usr/bin/env python3
import argparse, os, platform, shutil, subprocess, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent
IS_WIN = platform.system() == "Windows"
QT_VERSION = "6.6.2"
QT_MODULES = ["qtcharts"]
QT_ARCH = "win64_msvc2019_64" if IS_WIN else "gcc_64"
QT_DIR_NAME = "msvc2019_64" if IS_WIN else "gcc_64"
QT_HOST = "windows" if IS_WIN else "linux"
DEPS = ROOT / ".deps"
VENV = DEPS / "venv"
QT_ROOT = DEPS / "Qt"
QT_PREFIX = QT_ROOT / QT_VERSION / QT_DIR_NAME
BUILD = ROOT / "build"
BIN = VENV / ("Scripts" if IS_WIN else "bin")
EXE = ".exe" if IS_WIN else ""


def run(cmd, **kw):
    cmd = [str(c) for c in cmd]
    print("\n>>>", " ".join(cmd), flush=True)
    subprocess.run(cmd, check=True, cwd=kw.pop("cwd", ROOT), **kw)


def tool(name):
    return str(BIN / (name + EXE))


def step_submodules():
    if (ROOT / ".git").exists() and shutil.which("git"):
        run(["git", "submodule", "update", "--init", "--recursive"])


def step_venv():
    if not (BIN / ("python" + EXE)).exists():
        run([sys.executable, "-m", "venv", VENV])
    run([BIN / ("python" + EXE), "-m", "pip", "install", "--upgrade", "pip"])
    run([BIN / ("python" + EXE), "-m", "pip", "install", "conan>=2,<3", "aqtinstall"])


def step_qt():
    if QT_PREFIX.exists():
        print(f"Qt уже установлен: {QT_PREFIX}")
        return
    cmd = [
        tool("aqt"),
        "install-qt",
        QT_HOST,
        "desktop",
        QT_VERSION,
        QT_ARCH,
        "-O",
        QT_ROOT,
    ]
    if QT_MODULES:
        cmd += ["-m", *QT_MODULES]
    run(cmd)


def step_conan(build_type):
    run([tool("conan"), "profile", "detect", "--exist-ok"])
    run(
        [
            tool("conan"),
            "install",
            ".",
            f"--output-folder={BUILD}",
            "--build=missing",
            "-s",
            f"build_type={build_type}",
        ]
    )


def step_cmake(build_type, jobs):
    preset_cfg = "conan-default" if IS_WIN else f"conan-{build_type.lower()}"
    preset_build = f"conan-{build_type.lower()}"
    run(["cmake", "--preset", preset_cfg, f"-DCMAKE_PREFIX_PATH={QT_PREFIX}"])
    run(["cmake", "--build", "--preset", preset_build, "--parallel", str(jobs)])


def step_test(build_type):
    cmd = ["ctest", "--test-dir", BUILD, "--output-on-failure"]
    if IS_WIN:
        cmd += ["-C", build_type]
    run(cmd)


def step_run(build_type):
    exe = BUILD / (build_type if IS_WIN else "") / ("LabSuite" + EXE)
    env = os.environ.copy()
    if IS_WIN:
        env["PATH"] = str(QT_PREFIX / "bin") + os.pathsep + env["PATH"]
    run([exe], env=env)


def main():
    ap = argparse.ArgumentParser(description="Сборка LabSuite одной командой")
    ap.add_argument("--build-type", default="Release", choices=["Release", "Debug"])
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--clean", action="store_true", help="удалить build/ перед сборкой")
    ap.add_argument("--no-tests", action="store_true")
    ap.add_argument(
        "--run", action="store_true", help="запустить приложение после сборки"
    )
    a = ap.parse_args()

    if a.clean and BUILD.exists():
        shutil.rmtree(BUILD)
    step_submodules()
    step_venv()
    step_qt()
    step_conan(a.build_type)
    step_cmake(a.build_type, a.jobs)
    if not a.no_tests:
        step_test(a.build_type)
    print("\nГотово. Сборка в", BUILD)
    if a.run:
        step_run(a.build_type)


if __name__ == "__main__":
    try:
        main()
    except subprocess.CalledProcessError as e:
        sys.exit(e.returncode)
