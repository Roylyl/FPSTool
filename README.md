<p align="center"><img src="src/resources/fpstool.png" width="88" height="88" alt="FPSTool图标，银白色字母C与橙色枪械剪影"></p>

# FPSTool

[![版本](https://img.shields.io/badge/版本-1.0.0-345168?style=flat-square)](CMakeLists.txt) [![平台](https://img.shields.io/badge/Windows-x64-485565?style=flat-square)](#快速开始) [![许可](https://img.shields.io/badge/许可-Apache_2.0-58734a?style=flat-square)](LICENSE)

FPSTool是基于开源项目Vesta开发的精简中文版，面向Windows上的CS2。它保留游戏画面标记、观战者名单和炸弹状态面板，双击一个EXE即可使用。上游仓库为[Read1dno/vesta](https://github.com/Read1dno/vesta)。

[快速开始](#快速开始) · [快捷键](#快捷键) · [配置文件与日志](#配置文件与日志) · [从源码构建](#从源码构建) · [常见问题](#常见问题)

## 与上游项目的关系

FPSTool 1.0.0基于Vesta 1.2.5开发，对应上游提交`5a579ea`。游戏数据处理和图形叠加沿用上游实现。本项目将界面汉化，移除了自动瞄准、自动扳机和自定义准星，取消了设置主窗口与首次启动向导。常用显示设置已内置，日常操作只保留暂停、恢复和退出。

## 快速开始

使用编译好的版本只需要一个`FPSTool.exe`。发布版本可在[项目发布页](https://github.com/Roylyl/FPSTool/releases)查看，自行构建的文件位于工程的`build/bin/`目录。

1. 在64位Windows上启动CS2，等待游戏进入主菜单。
2. 双击`FPSTool.exe`。程序直接运行，首次使用内置配置，后续启动自动读取本机保存的设置。
3. 回到游戏。进入对局后，标记和面板会随游戏状态更新。启动时没有设置主窗口，也没有首次使用向导。

已经运行时，再次双击EXE会保留现有实例。要结束这次运行，使用下方的退出快捷键。

## 快捷键

| 快捷键 | 作用 |
| --- | --- |
| `Shift+Alt+W` | 在游戏前台暂停全部叠加显示，再按一次恢复当前设置。 |
| `Shift+Alt+E` | 完全退出FPSTool。下次需要时重新双击EXE启动。 |

临时暂停只对本次运行生效，下次启动默认开启。程序不占用`Ins`打开菜单。

## 游戏画面与悬浮面板

| 显示内容 | 默认表现 |
| --- | --- |
| 玩家 | 显示白色名称、武器、生命条、护甲条、状态标签和骨骼。名称使用1.28倍缩放，人物外框默认关闭。 |
| 地面物品 | 使用图标区分武器、投掷物和战术装备，最大显示距离为150，默认隐藏物品名称。 |
| 投掷物 | 使用指示器、图标和效果倒计时环。燃烧区域显示边界，渐变宽度为34像素，不透明度为45%。 |
| 雷达 | 显示敌人标记，以及投掷物的位置、轨迹和作用范围。玩家名称、血量、护甲和武器文字默认隐藏。 |
| 特效 | 抗闪光和烟雾显示默认开启，弹道曳光、场景命中标记和命中音效默认关闭。 |

### 观战者名单

标题左侧显示「观战者」，右侧显示人数。名单按行排列，人数为零时保留标题和计数。面板的位置与缩放随个人配置保存。

### 炸弹状态

炸弹安放后显示包点、预计剩余生命值和爆炸倒计时。圆环表示剩余时间，开始拆弹后还会显示拆弹进度。场景中同时保留已安放炸弹的指示器、倒计时环和安全区轮廓。

## 配置文件与日志

下面三处位置分别用于修改内置默认值、备份个人设置和排查问题。第一处是仓库里的文件，可以直接点击。后两处位于运行FPSTool的电脑上，`%TEMP%`代表当前Windows用户的临时目录。目录名沿用上游的`vesta`，因此即使程序名是FPSTool，也要按下面的原路径打开。

### 查看工程默认配置

点击[configs/legit.cfg](configs/legit.cfg)即可在GitHub上查看默认颜色、名称字号、显示开关和面板布局。如果已经下载源码，也可以打开工程根目录下的`configs`文件夹，用文本编辑器查看`legit.cfg`。构建时，这个文件的内容会写入EXE。只使用编译版的用户可以跳过这一步。

### 打开或备份本机配置

个人配置文件是`%TEMP%\vesta\configs\current.cfg`。它保存这台电脑当前用户的设置。

1. 按`Win+R`，粘贴`%TEMP%\vesta\configs`，按回车打开文件夹。
2. 找到`current.cfg`，右键选择「打开方式」→「记事本」即可查看。
3. 需要编辑、替换或备份时，先按`Shift+Alt+E`退出FPSTool，再操作文件。若目录里还没有`current.cfg`，先让程序在CS2进入主菜单后成功启动一次。

### 查找启动日志

日志目录是`%TEMP%\vesta\logs`。按`Win+R`，粘贴该目录并回车，再用记事本打开`journal.log`。遇到启动或显示异常时，可以按问题发生的时间查找对应记录。

如果习惯使用PowerShell，可以分别运行以下命令打开本机配置文件夹或日志文件夹。

```powershell
explorer.exe "$env:TEMP\vesta\configs"
explorer.exe "$env:TEMP\vesta\logs"
```

## 升级、换机与恢复默认值

| 场景 | 操作 |
| --- | --- |
| 在同一台电脑升级或移动EXE | 退出旧程序，再从新位置启动EXE。个人配置按Windows用户保存，移动EXE后仍能读取。 |
| 在新电脑使用内置样式 | 复制单个EXE，待CS2进入主菜单后启动。图标和默认配置已内置。 |
| 把现有布局带到新电脑 | 在新电脑成功运行一次FPSTool。两端都退出程序后，将旧电脑的`current.cfg`复制到新电脑的`%TEMP%\vesta\configs`目录，然后重新启动。 |
| 恢复当前版本的默认值 | 退出程序，将`current.cfg`改名为`current.cfg.bak`留作备份，再启动。要恢复原布局，退出程序并将备份还原为`current.cfg`。 |

## 从源码构建

准备Git、CMake 3.25或更高版本，以及Visual Studio 2022。安装Visual Studio时选择「使用C++的桌面开发」并包含Windows SDK。首次配置会获取工程指定的依赖，需要能够访问依赖源。

在工程根目录执行以下命令。

```powershell
cmake --preset release
cmake --build --preset release
```

Release构建生成`build/bin/FPSTool.exe`。产品版本在[CMakeLists.txt](CMakeLists.txt)中定义，构建时会同步写入Windows文件属性。需要分发自定义布局时，修改[内置默认配置](configs/legit.cfg)后重新构建即可。

## 常见问题

### 双击后没有出现主窗口，如何判断是否正常？

FPSTool直接叠加在游戏画面上。先确认CS2已进入主菜单，再启动工具并进入对局。若工具提示CS2仍在加载，等游戏加载完成后重新启动；若提示版本不兼容，请使用与当前CS2版本匹配的FPSTool。

### 为什么要等炸弹安放后才能看到炸弹面板？

炸弹面板显示的是当前包点、爆炸倒计时和拆弹进度，只有炸弹安放后才会出现。观战者名单独立显示。

### 为什么重新编译后仍然显示旧布局？

启动时，FPSTool先加载EXE中的默认配置，再读取本机的`current.cfg`。因此，改动工程里的`legit.cfg`并重新构建后，已保存的个人设置仍然优先。要查看新版本的内置布局，可按[恢复默认值的步骤](#升级换机与恢复默认值)暂时移开个人配置。

## 开源许可与版权归属

FPSTool沿用Vesta的Apache License 2.0。Vesta原作者为Read1dno，上游版权声明为`Copyright 2026 Read1dno`。再分发源码或二进制时，应随附许可证副本，保留适用的版权与归属声明，并在修改过的文件中注明变更。完整条件见[LICENSE](LICENSE)，上游归属与本版本的改动说明见[NOTICE](NOTICE)。

第三方组件按各自的许可证分发。例如，Dear ImGui和Lua采用MIT许可，LZ4采用BSD-2-Clause许可。依赖及其上游地址见[第三方声明](THIRD_PARTY_NOTICES.md)，内嵌音效另有[素材许可说明](src/resources/sounds/LICENSE.md)。

## Windows代码签名与构建来源

当前本地构建的`FPSTool.exe`版本为1.0.0，未使用Windows Authenticode代码签名证书，签名状态为`NotSigned`。如需检查手中的文件，可在EXE所在目录运行以下PowerShell命令，查看签名状态和签名者证书。

```powershell
Get-AuthenticodeSignature -LiteralPath .\FPSTool.exe |
    Select-Object Status, SignerCertificate
```

仓库还配置了GitHub Actions构建来源证明。发布工作流成功运行后，该证明可用于核对发布文件来自哪个仓库、提交和工作流。Windows发布者证书则通过上面的Authenticode命令单独检查。工作流定义见[release.yml](.github/workflows/release.yml)。
