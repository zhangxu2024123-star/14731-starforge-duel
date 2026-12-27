# 14731 · 锻星决 / Starforge Duel

在星仪桥选用熔锤或星枪，靠五帧格反和命中取消争夺先手，赢下两轮夺取炉心。

UE 5.9.0 · 困难横版格斗 · Windows 11 · 1280×720

![引擎实机](renders/win_04_deflect.png)

**开始游玩**　将题包解压到可写的短路径，在包含本文件的目录打开 PowerShell。先按 [运行环境](ENVIRONMENT.md) 准备 UE、MSVC 和 Python 依赖。

```powershell
$env:UE_ROOT='G:\Epic Games\UE_5.9'
$env:UE_SDKS_ROOT='E:\GPU6Tools\AutoSDK'
$env:VCVARS64='E:\GPU6Tools\VS2022\VC\Auxiliary\Build\vcvars64.bat'
$env:PYTHONUTF8='1'
python tests/ueverify.py reference
python tests/ueverify.py play
```

Enter 进街机，T 进训练。A/D 选甲或移动，H 切换难度或训练防守，J/K/L 轻中重击，I 必杀，空格防御，左 Shift 闪避，P 暂停，R 重赛。

**制作题目**　先看 [题面与数值](PROBLEM.md) 和 [起始任务](starter/TODO.md)。起点为 starter/ForgeLab.uproject，参考为 reference/Starforge.uproject。两个工程各自独立。按题作答时可只取题面和 starter。

**复核成品**　逻辑 57/57，UE 游戏窗口 28/28，胜负两路共 18 张 1280×720 实机 PNG。详见 [交接表](HANDOFF.md)、[试玩评分](PLAYTEST_RUBRIC.md)、[设计演变](CHANGES.md) 和 [授权](RIGHTS.md)。先验证原包 SHA256SUMS.txt，再在副本复测，脚本会刷新证据文件。

横向判定配合分层透视，静音，英文 HUD，桌面键盘。提供 UE 编辑器游戏模式源码工程，未制作独立安装程序。实测均为自动输入，未进行真人评分。固定种子便于复验，精确读帧策略表现不能推算真人胜率。
