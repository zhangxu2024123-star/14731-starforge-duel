# 锻星决 · ForgeLab 起始工程

用随包 ENVIRONMENT.md 的 UE 版本编译 ForgeLabEditor，打开 ForgeLab.uproject，点击 Play。也可从题包根目录执行 python tests/ueverify.py starter，再执行 python tests/ueverify.py lab。看到橙色熔炉、两处占位体和顶部 TODO 提示后，用 A / D 移动左侧标记。关闭窗口即可退出。

起点文件为 Source/ForgeLab/ForgeLabMode.cpp。场景底图是随题提供的原创素材 Content/Forge/Orrery.png。默认使用引擎 Entry 地图，Play 时由 HUD 加载底图。当前只有坐标示范，不含成品角色、攻击判定、AI、回合或回放答案。

1. 按题面拆出固定 60 Hz 的战斗状态，将输入边沿与持续按键分开。移动并夹紧两个角色，验证近身不穿越。
2. 实现两套帧表、格反与护甲、消耗型必杀。用“射程内最后一格”和“射程外第一格”验证碰撞。
3. 增加近身决策、空招惩罚和低血加速，分别记录主动与消极打法。实现训练、选角、三局两胜、局间选择、重赛。
4. 用原创角色动作替换标记，加上舞台前景、血条、护甲、能量和读秒。测试帧率不同的情况。
5. 完成题面专项 AC 和试玩记录，所有胜负图从 UE 实际运行窗口获取。
