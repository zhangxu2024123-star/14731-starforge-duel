# 14731 · 锻星决 / Starforge Duel · 复核指南

在星仪桥选用熔锤或星枪，靠五帧格反和命中取消争夺先手，赢下两轮夺取炉心。

采用 UE 5.9.0。先按 ENVIRONMENT.md 配置。在根目录执行 `python tests/ueverify.py all`，再用 `python tests/ueverify.py play` 实操。可运行 `python tests/ueverify.py lab` 对照起点。编译产物位于各工程 Binaries/Win64/UnrealEditor-模块名.dll，哈希见 EVIDENCE.json。包内仅保留可重建源文件和证据。

Enter 进街机，T 进训练。A/D 选甲或移动，H 切换难度或训练防守，J/K/L 轻中重击，I 必杀，空格防御，左 Shift 闪避，P 暂停，R 重赛。

**实测**　逻辑 57/57，UE 游戏窗口 28/28，胜负两路共 18 张 1280×720 实机 PNG。 `python tests/logic.py` 编译独立 C++ 测试。tools/balance.json 汇总 256 场，tests/balance.log 记录各组首场和总胜数。困难两角色各 16 个种子，格反取消策略各胜 16 场，重复重击各胜 0 场。tests/tuning.log 另列三个反应间隔。

**窗口回放**　Pilot.h 依据实时状态给出按键，驱动与正常游戏相同的步进函数，每个渲染帧最多推进 4 个 60 Hz 逻辑步。截图等待期间停止推进。困难星枪 2 比 0，末轮 940 对 0，22 次实击、5 次格反、最长三连、7 次必杀。重击前压的熔锤 0 比 2，末轮 0 对 764。两局都在重赛后恢复满血和零胜场。

**独立输入**　tests/keyboard 下 initial 与 input 分别记录启动和模拟键盘后的 UE 视口。起点 D 使左侧标记右移。参考工程按 T、D、Enter 进入星枪训练，向右移动、J 轻击和 P 暂停。以键盘事件日志和两张图对照，附加图不计入 renders。

|原验收|复核办法与通过阈值|本次证据|
|---|---|---|
|1 题目完整|逐字核对需求和五条验收，分别构建两个工程，起点可左右移动且有 TODO，成品能进入正常玩法。|PROBLEM.md、starter/TODO.md、ENVIRONMENT.md、两份 build 日志、tests/keyboard 下起点图|
|2 可玩可验收|执行 `python tests/ueverify.py all`，两个编译目标和两局退出码均为 0，win 和 lose 各有一次 COMPLETE、重开通过，零 FAIL。|tests/win-proof.log 与 lose-proof.log，renders 下 18 张实机图|
|3 双验收材料|`python tests/logic.py` 应通过 57 项。引擎回放通过 28 项。独立试玩按 P1–P6 共 100 分，80 分起且无硬否决。|tests/logic.json、smoke.json、PLAYTEST_RUBRIC.md，人工分数留空|
|4 需求可追溯|按题面专项表复验每个边界和关卡，核对每张 PNG 的字节数与 SHA-256，尺寸至少 1280×720。|tests/check.cpp、tools、EVIDENCE.json、SHA256SUMS.txt|
|5 来源与授权|逐项核对工程、美术、工具与许可证位置，原创授权明确包含 AI 训练、评测、改写和加工。无私密数据和凭证。|RIGHTS.md、licenses、原创源码及调参工具|

**局限与待复核**　横向判定配合分层透视，静音，英文 HUD，桌面键盘。提供 UE 编辑器游戏模式源码工程，未制作独立安装程序。实测均为自动输入，未进行真人评分。固定种子便于复验，精确读帧策略表现不能推算真人胜率。操作体验可由复核者按评分表另行记录。无待补的程序模块。

|UE 视口原图|路线|字节|
|---|---|---:|
|[lose_02_select.png](renders/lose_02_select.png)|lose|761868|
|[lose_03_approach.png](renders/lose_03_approach.png)|lose|772178|
|[lose_04_punished.png](renders/lose_04_punished.png)|lose|759190|
|[lose_05_retaliate.png](renders/lose_05_retaliate.png)|lose|761669|
|[lose_06_enemy_nova.png](renders/lose_06_enemy_nova.png)|lose|648852|
|[lose_07_forge.png](renders/lose_07_forge.png)|lose|518702|
|[lose_08_round2.png](renders/lose_08_round2.png)|lose|775013|
|[lose_10_defeat.png](renders/lose_10_defeat.png)|lose|538568|
|[win_01_title.png](renders/win_01_title.png)|win|776255|
|[win_02_select.png](renders/win_02_select.png)|win|763522|
|[win_03_approach.png](renders/win_03_approach.png)|win|766371|
|[win_04_deflect.png](renders/win_04_deflect.png)|win|753115|
|[win_05_chain.png](renders/win_05_chain.png)|win|768504|
|[win_06_nova.png](renders/win_06_nova.png)|win|639551|
|[win_07_forge.png](renders/win_07_forge.png)|win|518716|
|[win_08_round2.png](renders/win_08_round2.png)|win|767826|
|[win_09_overdrive.png](renders/win_09_overdrive.png)|win|759242|
|[win_10_victory.png](renders/win_10_victory.png)|win|541975|

## 引擎协议副本

见 licenses/UE-5.9 两份原文及 SOURCE.md。原始文件与本题原创授权范围分列于 RIGHTS.md。
