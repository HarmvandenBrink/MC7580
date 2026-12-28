Import("env")
import os, subprocess, time

# firmware files are called MC7580.bin and MC7580-merged.bin (Heltec V3); other boards get the environment name, e.g. MC7580_V4.bin
env.Replace(PROGNAME=env["PIOENV"])

# version info shown at the bottom of the settings: git commit and build time
sha = os.environ.get("GITHUB_SHA", "")
if not sha:
    try:
        sha = subprocess.check_output(["git", "rev-parse", "HEAD"], stderr=subprocess.DEVNULL).decode().strip()
    except Exception:
        sha = ""
sha = (sha[:7] or "onbekend")
env.Append(CPPDEFINES=[
    ("GIT_COMMIT", env.StringifyMacro(sha)),
    ("BUILD_EPOCH", int(time.time())),
])
