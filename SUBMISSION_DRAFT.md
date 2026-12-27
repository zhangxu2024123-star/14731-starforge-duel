# 14731 · 锻星决 / Starforge Duel · UE5 困难横版格斗

仓库 URL　________

发行包 URL　________

在星仪桥选用熔锤或星枪，靠五帧格反和命中取消争夺先手，赢下两轮夺取炉心。包含逐字原始需求与验收、独立起始工程和 TODO、参考成品、数值题面、运行说明、源码、真实截图、可执行测试、调参过程与 100 分试玩量表。

Windows 11、RTX 4070 Ti SUPER、Unreal Engine 5.9.0。解压 14731_starforge-duel_v1.zip 后按 ENVIRONMENT.md 准备工具，执行 `python tests/logic.py` 和 `python tests/ueverify.py all`。用 `python tests/ueverify.py play` 进入正常游戏窗口。

Enter 进街机，T 进训练。A/D 选甲或移动，H 切换难度或训练防守，J/K/L 轻中重击，I 必杀，空格防御，左 Shift 闪避，P 暂停，R 重赛。

逻辑 57/57，UE 游戏窗口 28/28，胜负两路共 18 张 1280×720 实机 PNG。困难星枪 2 比 0，末轮 940 对 0，22 次实击、5 次格反、最长三连、7 次必杀。重击前压的熔锤 0 比 2，末轮 0 对 764。两局都在重赛后恢复满血和零胜场。tools/balance.json 汇总 256 场，tests/balance.log 记录各组首场和总胜数。困难两角色各 16 个种子，格反取消策略各胜 16 场，重复重击各胜 0 场。tests/tuning.log 另列三个反应间隔。证据位于 tests、renders 和 EVIDENCE.json，逐文件校验见 SHA256SUMS.txt。原创部分允许 AI 训练、评测和改写加工，外部依赖及其许可见 RIGHTS.md。

横向判定配合分层透视，静音，英文 HUD，桌面键盘。提供 UE 编辑器游戏模式源码工程，未制作独立安装程序。实测均为自动输入，未进行真人评分。固定种子便于复验，精确读帧策略表现不能推算真人胜率。
