"""Dry-run the actual HUD event predicates. No graphics or proof files are produced."""
from pathlib import Path
import sys
import tempfile
import subprocess
import os
import shutil

root = Path(__file__).resolve().parents[1]
src = root / "reference/Source/Starforge"
hud = (src / "StarforgeMode.cpp").read_text(encoding="utf8")
body = hud.split("void AForgeHUD::Verify()",1)[1].split("    auto& G=Duel;",1)[1].split("        if(bStopped){",1)[0]
# Keep the tick loop, Snap conditions and Test predicates as written for UE.
body = body.replace("Frames.Num()", "int(frames.size())").replace("TEXT(", "(")
cpp = r"""
#include "Pilot.h"
#include <set>
#include <string>
#include <cstdio>
struct Observer {
    sf::Game G;
    bool bWin=false,bStopped=false;
    int failures=0;
    std::set<std::string> frames;
    void Test(bool pass,const char* label){
        if(!pass) ++failures;
        std::printf("%s %s %d %s\n", bWin?"win":"lose",pass?"ok":"ERROR",G.clock,label);
    }
    bool Snap(const char* label,bool pass){
        if(!frames.insert(label).second)return false;
        Test(pass,label);
        return true;
    }
    void draw(){
""" + body + r"""
            if(bStopped)return;
        }
    }
};
int main(){
    int status=0;
    for(bool win:{true,false}){
        Observer o;
        o.bWin=win;
        for(int i=0;i<20000 && !o.bStopped;++i)o.draw();
        std::printf("route=%s events=%zu failures=%d stopped=%d\n",win?"win":"lose",o.frames.size(),o.failures,int(o.bStopped));
        if(!o.bStopped||o.failures)status=1;
    }
    return status;
}
"""
with tempfile.TemporaryDirectory(dir=root / "tests") as temp:
    setup = Path(os.environ.get("VCVARS64", r"E:\GPU6Tools\VS2022\VC\Auxiliary\Build\vcvars64.bat"))
    folder=Path(temp)
    (folder/"observer.cpp").write_text(cpp, encoding="utf8")
    command = 'cl.exe /nologo /std:c++20 /W4 /WX /EHsc /utf-8 /I"{}" observer.cpp'.format(src)
    (folder/"observer.cmd").write_text("@echo off\n"+('call "{}" >nul || exit /b 2\n'.format(setup) if not shutil.which("cl.exe") else "")+command+" || exit /b 3\nobserver.exe\n",encoding="mbcs")
    result=subprocess.run(["cmd.exe","/d","/c","observer.cmd"],cwd=temp,env={**os.environ,"TEMP":temp,"TMP":temp},
                          stdout=subprocess.PIPE,stderr=subprocess.STDOUT)
    output=result.stdout.decode("mbcs",errors="replace").replace("\r\n","\n")
    print(output,end="")
    (root/"tests/routes.log").write_text("python tests/routes.py (predicate dry run only)\n"+output,encoding="utf8")
    sys.exit(result.returncode)
