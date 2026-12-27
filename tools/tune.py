"""Compare AI reaction intervals using the current engine-independent rules in an isolated copy."""
from pathlib import Path
import tempfile, shutil, subprocess, sys
root=Path(__file__).resolve().parents[1]
def compare():
    lines=["python tools/tune.py","automated sweep, 2 styles x 4 policies x 16 seeds per difficulty"]
    for delay in (14,10,7):
        with tempfile.TemporaryDirectory(dir=root/"tests") as tmp:
            temp=Path(tmp)
            for rel in ("tests/logic.py","tools/sim.cpp","reference/Source/Starforge/Pilot.h","reference/Source/Starforge/Duel.h"):
                (temp/rel).parent.mkdir(exist_ok=True,parents=True)
                shutil.copyfile(root/rel,temp/rel)
            header=temp/"reference/Source/Starforge/Duel.h"
            src=header.read_text(encoding="utf8")
            assert src.count("hard?10:19")==1
            header.write_text(src.replace("hard?10:19",f"hard?{delay}:19"),encoding="utf8")
            process=subprocess.run([sys.executable,"tests/logic.py","--balance"],cwd=temp,capture_output=True,text=True,check=True)
            lines.append(f"interval={delay} exit={process.returncode}")
            lines.extend(row for row in process.stdout.splitlines() if row.startswith("level=1 "))
    print("\n".join(lines))
    (root/"tests/tuning.log").write_text("\n".join(lines)+"\n", encoding="utf8")
if __name__=="__main__":
    compare()
