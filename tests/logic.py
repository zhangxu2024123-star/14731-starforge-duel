"""Compile the shared header with MSVC x64. No UE installation required."""
import argparse
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

root = Path(__file__).resolve().parents[1]
here = root / "tests"
src = root / "reference/Source/Starforge"

def run(sim):
    source = root / ("tools/sim.cpp" if sim else "tests/check.cpp")
    setup = Path(os.environ.get("VCVARS64", r"E:\GPU6Tools\VS2022\VC\Auxiliary\Build\vcvars64.bat"))
    log = here / ("balance.log" if sim else "logic.log")
    with tempfile.TemporaryDirectory(dir=here) as scratch:
        command = 'cl.exe /nologo /std:c++20 /EHsc /permissive- /utf-8 /W4 /WX /O2 /I"{}" "{}" /Fe:duel.exe'.format(src, source)
        batch = Path(scratch) / "make.cmd"
        batch.write_text("@echo off\n"+('call "{}" >nul || exit /b 2\n'.format(setup) if not shutil.which("cl.exe") else "")+command+"\n", encoding="mbcs")
        def launch(args):
            return subprocess.run(args,cwd=scratch,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,
                                  env={**os.environ,"TMP":scratch,"TEMP":scratch})
        build = launch(["cmd.exe","/d","/c","make.cmd"])
        data = build.stdout.decode("mbcs",errors="replace")
        command = command.replace(str(root), ".")
        out = f"python tests/logic.py{' --balance' if sim else ''}\n{command}\n{data}build_exit={build.returncode}\n"
        if build.returncode:
            log.write_text(out, encoding="utf8")
            print(out,file=sys.stderr)
            if not sim: print(json.dumps(dict(passed=0,total=0)))
            return build.returncode
        done = launch([str(Path(scratch) / "duel.exe")])
        body = done.stdout.decode("utf8").replace("\r\n", "\n")
        log.write_text(out+"duel.exe\n"+body+f"run_exit={done.returncode}\n",encoding="utf8")
        if not sim:
            summary=json.loads(body.strip().splitlines()[-1])
            (here/"logic.json").write_text(json.dumps(summary)+"\n", encoding="utf8")
        print(body.strip())
        return done.returncode

if __name__ == "__main__":
    parser=argparse.ArgumentParser()
    parser.add_argument("--balance",action="store_true",help="run strategy sweep")
    sys.exit(run(parser.parse_args().balance))

