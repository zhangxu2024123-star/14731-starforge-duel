# 14731 · 锻星决 / Starforge Duel · 来源与授权范围

本题的原创交付内容允许接收方复制、存储、运行、展示、分发、改写、加工、制作衍生版本，以及用于 AI 模型训练与评测，包括数据整理、标注、微调和回归验证。此授权覆盖交付方有权许可的原创部分，不转授引擎、工具、商标或其他第三方权利。

|内容|来源与边界|
|---|---|
|题面|需求和验收五条来自委托方所给任务书。其余设计、参数、说明、测试及原创工程由 AI 辅助为本题编写。|
|程序与美术|tools/art.py 生成 Orrery、Bridge，tools/armor.py 生成 Maul、Lance 各 12 个姿态。成图在 reference/Content/Forge。起点只复用原创 Orrery。文字由本地 UE 的引擎字体接口绘制，不附任何字体文件。无购买素材、现成商业角色、音频、外部游戏库或自带插件包。|
|引擎与地图|Epic Games Unreal Engine 5.9.0。Entry 空地图、渲染、输入和引擎模块由接收方本机提供。未将引擎源码、二进制、模板或 Starter Content 放入题包。实机图为本作在引擎内的运行记录。|
|编译与脚本|VS Build Tools 2022、Windows SDK、.NET Framework SDK、CPython 3.12.2 为外部工具，各自单独安装。没有分发其二进制或头文件。|
|图像检查|Pillow 13.0.0 仅供测试与制图。项目来源 https://pypi.org/project/pillow/13.0.0/ ，许可原文见 licenses/Pillow-13.0.0.txt。|
|美术生成|NumPy 2.3.5 仅重绘时使用。来源 https://pypi.org/project/numpy/2.3.5/ ，BSD 及附属许可原文见 licenses/numpy-2.3.5.txt。|

**许可原文位置**　UE 为外部商业引擎。Epic 官方 Unreal Engine End User License Agreement 原文 https://www.unrealengine.com/eula ，安装时亦由 Epic Games Launcher 展示。适用版本以安装者实际签署的协议为准。随包保留 Epic 5.9 分支的 [许可原文](licenses/UE-5.9/LICENSE.md) 与 [纯文本版](licenses/UE-5.9/LICENSE.txt)，详见 [下载来源与校验](licenses/UE-5.9/SOURCE.md)。Microsoft 工具条款见 Visual Studio Installer 与各 SDK 安装许可。Python 许可原文 https://docs.python.org/3.12/license.html 。

未使用真实生产数据、私人照片或第三方游戏素材。测试通过虚拟角色与固定输入产生，运行输出已处理本机用户名、工程绝对目录、设备标识与会话信息。交付内容不依赖账户或有效凭证。
