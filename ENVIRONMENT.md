# 14731 · 锻星决 / Starforge Duel · 可复现环境

**本机**　Windows 11 专业版 26H2 10.0.26300.10251，i7-14700K，RTX 4070 Ti SUPER，NVIDIA 621.40。Epic UE 5.9.0-61469031+++UE5+Release-5.9，Editor Win64 Development，Direct3D 11，1280×720。VS 2022 Build Tools，MSVC 14.44.35230，Windows SDK 10.0.22621.0，UBT 自带 .NET 10.0。Python 3.12.2，Pillow 13.0.0。另用 NumPy 2.3.5 生成素材。无需 Node 或浏览器。

**工具准备**　使用可写短路径解压，例如 D:\QA\14731。先核对 SHA256SUMS.txt，在副本中复跑。Python 须能导入 PIL。可用 `python -m pip install Pillow==13.0.0 numpy==2.3.5` 准备依赖。开发机以 PYTHONPATH 指向隔离安装目录。UE、C++ 桌面开发工具、Windows SDK 和 .NET Framework SDK 需预装。全部依赖和运行时须在离线前备齐。游戏代码无需联网。

下列为本机变量。其他机器替换路径。UE_SDKS_ROOT 仅用于本机的 AutoSDK 配置，本机的 HostWin64\Win64\Windows Kits\NETFXSDK\4.6.2 下有微软 SDK 的 Include\um 和 Lib\um\x64。若用 VS 安装程序常规注册兼容的 .NET Framework SDK，可省去这行。不要把运行时当成开发包。若未识别 SDK，重新打开终端再编译。

```powershell
$env:UE_ROOT='G:\Epic Games\UE_5.9'
$env:UE_SDKS_ROOT='E:\GPU6Tools\AutoSDK'
$env:VCVARS64='E:\GPU6Tools\VS2022\VC\Auxiliary\Build\vcvars64.bat'
$env:PYTHONUTF8='1'
python tests/logic.py
python tests/routes.py
python tests/logic.py --balance
python tools/tune.py
python tests/ueverify.py reference
python tests/ueverify.py starter
python tests/ueverify.py smoke
```

`python tests/ueverify.py all` 合并两个编译目标和两局自动验证。日志使用相对项目路径，脚本调用 Build.bat 和 UnrealEditor.exe 时解析为绝对路径。关闭已有同一工程窗口再重建。首次编译着色器和加载模块可能耗时数分钟。引擎附带插件 Fab、编辑器控件注册等警告保留在输出中。部分本地化的链接器提示可能有编码异常，构建结果和退出码见日志末尾。

**正常运行**　`python tests/ueverify.py play` 打开 reference\Starforge.uproject，`python tests/ueverify.py lab` 打开 starter\ForgeLab.uproject。两者使用 UnrealEditor.exe 的 -game 独立游戏窗口，去掉 AutoRoute 即为通常键盘入口。引擎内置 /Engine/Maps/Entry 承载 C++ GameMode 和 HUD。Enter 进街机，T 进训练。A/D 选甲或移动，H 切换难度或训练防守，J/K/L 轻中重击，I 必杀，空格防御，左 Shift 闪避，P 暂停，R 重赛。没有持久化进度。退出后重新启动回到标题，重新解压可恢复初始证据。

**额外按键复核**　编译后顺序执行 `python -B tests/keyboard.py starter` 和 `python -B tests/keyboard.py reference`。Windows 脚本只向自己启动的 1280×720 UE 窗口发送消息。保持窗口可见，F9 引擎截图位于 tests/keyboard。脚本验证进程退出、画面尺寸和变化，状态文本需看图判断。此项独立于自动胜负计数。并行启动时，UE 自带的 ModelContextProtocol 插件曾争用默认回环端口，导致日志出现错误。脚本为各工程指定独立的本机插件端口，参考工程为 14731，起点为 14732。

**记录**　tests/session.log 按顺序保留测试命令、各次退出码与摘要。build-reference.log、build-starter.log、win.log、lose.log 是引擎工具和游戏进程标准输出，已替换用户路径及隐私行，统一换行。运行时日志时间戳使用 UTC。两份 proof 日志只摘录事件。结果文件 tests/logic.json 与 tests/smoke.json 分开统计机制断言及窗口事件，后者包含截图落地等检查。DLL 哈希为本次构建记录，重编因绝对路径等因素可能变化。

```text
{"passed":57,"total":57}
build-reference exit 0 time 95.62
built UnrealEditor-Starforge.dll ea1420a6b4e4f5ca2658b0777a5292e2b2b451213a90151894d7c85b1f65e1c5
build-starter exit 0 time 31.62
built UnrealEditor-ForgeLab.dll 91fcf61329d6df058a1cc025a421ee9b8ca05332fef3dfc8d362b9da33b2c116
win exit 0 time 49.42
PROOF COMPLETE win
lose exit 0 time 50.94
PROOF COMPLETE lose
{"passed": 28, "total": 28, "images": 18}
```
