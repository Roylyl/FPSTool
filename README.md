<p align="center"><img src="src/resources/fpstool.png" width="88" height="88" alt="FPSTool图标，银白色字母C与橙色枪械剪影"></p>

# FPSTool

[![版本](https://img.shields.io/badge/版本-1.0.0-345168?style=flat-square)](CMakeLists.txt) [![平台](https://img.shields.io/badge/Windows-x64-485565?style=flat-square)](#快速开始) [![许可](https://img.shields.io/badge/许可-Apache_2.0-58734a?style=flat-square)](LICENSE)

FPSTool是基于开源项目Vesta开发的精简中文版，面向Windows上的CS2。它保留游戏画面标记、观战者名单和炸弹状态面板，双击一个EXE即可使用。上游仓库为[Read1dno/vesta](https://github.com/Read1dno/vesta)。

## 与上游项目的关系

FPSTool 1.0.0基于Vesta 1.2.5开发，对应上游提交`5a579ea`。游戏数据处理和图形叠加沿用上游实现。本项目将界面汉化，移除了自动瞄准、自动扳机和自定义准星，取消了设置主窗口与首次启动向导。常用显示设置已内置，日常操作只保留暂停、恢复和退出。

## 快速开始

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

## 配置、升级与换机

默认配置和图标都已嵌入EXE。普通使用只需复制`FPSTool.exe`，源码工程仅在重新构建时需要。

| 位置 | 用途 |
| --- | --- |
| [configs/legit.cfg](configs/legit.cfg) | 工程内的默认配置。这里定义颜色、名称字号、面板位置和各项显示开关，重新编译后写入EXE。 |
| `%TEMP%\vesta\configs\current.cfg` | 当前Windows用户的个人设置。程序保留原有目录名，升级或更换EXE位置后仍能读取。 |
| `%TEMP%\vesta\logs` | 运行日志目录，启动失败时可在此查看记录。 |

同一台电脑升级时，先退出旧版，再运行新版即可。要把个人设置带到另一台电脑，可先在新电脑运行并退出一次FPSTool，再将旧电脑的`current.cfg`复制到新电脑的对应目录。只复制EXE时，新电脑首次运行使用该版本的内置默认值。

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

本机已有的`current.cfg`优先于EXE中的默认值。若要体验新默认值，先退出程序，将现有`current.cfg`改名备份，再启动FPSTool。需要恢复原布局时，退出程序并将备份放回原位即可。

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
