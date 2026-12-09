<p align="center"><img src="src/resources/fpstool.png" width="112" alt="FPSTool，银白色字母C与橙色枪械剪影"></p>
<h1 align="center">FPSTool</h1>

<p align="center">基于<a href="https://github.com/Read1dno/vesta">Vesta</a>的精简中文CS2叠加工具，提供画面标记、观战者名单和炸弹倒计时。</p>

<p align="center">
  <a href="https://github.com/Roylyl/FPSTool/releases/latest"><img src="https://img.shields.io/github/v/release/Roylyl/FPSTool?style=flat-square&amp;display_name=tag&amp;color=345168" alt="GitHub最新正式版"></a>
  <a href="https://github.com/Roylyl/FPSTool/releases"><img src="https://img.shields.io/github/downloads/Roylyl/FPSTool/total?style=flat-square&amp;color=536879" alt="GitHub发布附件累计下载次数"></a>
  <a href="#快速开始"><img src="https://img.shields.io/badge/Windows-x64-455564?style=flat-square" alt="适用于64位Windows"></a>
  <a href="LICENSE"><img src="https://img.shields.io/badge/license-Apache_2.0-52685b?style=flat-square" alt="Apache License 2.0"></a>
  <a href="https://github.com/Roylyl/FPSTool/issues"><img src="https://img.shields.io/github/issues/Roylyl/FPSTool?style=flat-square&amp;color=526073" alt="GitHub问题反馈"></a>
</p>

<p align="center">
  <a href="#快速开始">快速开始</a> · <a href="#游戏画面与悬浮面板">画面显示</a> · <a href="#配置文件与日志">配置与日志</a> · <a href="#从源码构建">源码构建</a> · <a href="https://github.com/Roylyl/FPSTool/releases">发布页</a>
</p>

## 快速开始

1. 从[1.0.0发布页](https://github.com/Roylyl/FPSTool/releases/tag/V1.0.0)的Assets中下载`FPSTool-1.0.0.exe`。自行编译的可执行文件位于`build/bin/`。
2. 在64位Windows上启动CS2，等游戏进入主菜单后，再双击`FPSTool-1.0.0.exe`。
3. 回到对局查看叠加内容。观战者面板显示当前人数和名单，炸弹安放后才会出现倒计时面板。程序没有单独的设置窗口，重复双击会保留已运行的实例。

## 快捷键

| 快捷键 | 作用 |
| --- | --- |
| `Shift+Alt+W` | 在游戏前台暂停全部叠加显示，再按一次恢复当前设置。 |
| `Shift+Alt+E` | 完全退出FPSTool。下次需要时重新双击EXE启动。 |

临时暂停只对本次运行生效，下次启动默认开启。程序不占用`Ins`打开菜单。

## 游戏画面与悬浮面板

以下是首次启动时的内置样式。已有个人配置的用户会看到自己保存的布局。

| 显示内容 | 默认表现 |
| --- | --- |
| 玩家 | 显示白色名称、武器、生命条、护甲条、状态标签和骨骼。名称使用1.28倍缩放，人物外框默认关闭。 |
| 地面物品 | 使用图标区分武器、投掷物和战术装备，最大显示距离为150，默认隐藏物品名称。 |
| 投掷物 | 使用指示器、图标和效果倒计时环。燃烧区域显示边界，渐变宽度为34像素，不透明度为45%。 |
| 雷达 | 显示敌人标记，以及投掷物的位置、轨迹和作用范围。玩家名称、血量、护甲和武器文字默认隐藏。 |
| 特效 | 抗闪光和烟雾显示默认开启，弹道曳光、场景命中标记和命中音效默认关闭。 |

### 观战者名单

人数显示在标题右侧，名称逐行排列。面板显示「观战者 0」时，表示名单为空。面板位置和缩放从个人配置读取。

### 炸弹状态

炸弹安放后显示包点、预计剩余生命值和爆炸倒计时。圆环表示剩余时间，开始拆弹后还会显示拆弹进度。场景中同时保留已安放炸弹的指示器、倒计时环和安全区轮廓。

## 配置文件与日志

### 仓库里的默认配置

[打开工程默认配置文件](configs/legit.cfg)。`configs/legit.cfg`中的颜色、字号和显示开关会在编译时写入EXE。如果已下载源码，用文本编辑器打开工程根目录下的这个文件即可查看。

以下两处是本机路径。`%TEMP%`会由Windows展开为当前用户的临时目录。FPSTool沿用上游的`vesta`目录名，所以移动或重命名EXE后，程序仍能找到原来的配置和日志。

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

Release构建生成`build/bin/FPSTool-1.0.0.exe`。产品版本在[CMakeLists.txt](CMakeLists.txt)中定义，构建时会同步写入Windows文件属性。需要分发自定义布局时，修改[内置默认配置](configs/legit.cfg)后重新构建即可。

## 启动排查

| 遇到的情况 | 可以怎么做 |
| --- | --- |
| 提示CS2尚未运行或仍在加载 | 打开CS2并等它进入主菜单，再双击EXE。如果仍有提示，按上文步骤打开`journal.log`，查看启动时刻的记录。 |
| 提示当前版本不支持此版本的CS2 | 记录游戏版本、FPSTool版本和完整提示文字，查看[发布页](https://github.com/Roylyl/FPSTool/releases)是否有适配版本。反馈时可以附上对应时间段的日志。 |
| 编译了新默认配置，画面仍是旧布局 | 启动时会先载入内置配置，再读取`current.cfg`。要查看新的内置样式，按[配置迁移表](#升级换机与恢复默认值)中的步骤备份并恢复默认值。 |

## 与上游项目的关系

FPSTool 1.0.0基于Vesta 1.2.5的提交`5a579ea`开发，沿用上游的游戏数据处理和图形叠加实现。本版使用简体中文，移除了自动瞄准、自动扳机、自定义准星、设置主窗口和首次启动向导。保留的显示功能通过内置配置启动，游戏键位继续由CS2管理。上游仓库为[Read1dno/vesta](https://github.com/Read1dno/vesta)。

## 开源许可与版权归属

FPSTool沿用Vesta的Apache License 2.0。Vesta原作者为Read1dno，上游版权声明为`Copyright 2026 Read1dno`。再分发源码或二进制时，应随附许可证副本，保留适用的版权与归属声明，并在修改过的文件中注明变更。完整条件见[LICENSE](LICENSE)，上游归属与本版本的改动说明见[NOTICE](NOTICE)。

第三方组件按各自的许可证分发。例如，Dear ImGui和Lua采用MIT许可，LZ4采用BSD-2-Clause许可。依赖及其上游地址见[第三方声明](THIRD_PARTY_NOTICES.md)，内嵌音效另有[素材许可说明](src/resources/sounds/LICENSE.md)。

## Windows代码签名与构建来源

当前本地构建的`FPSTool-1.0.0.exe`版本为1.0.0，未使用Windows Authenticode代码签名证书，签名状态为`NotSigned`。如需检查手中的文件，可在EXE所在目录运行以下PowerShell命令，查看签名状态和签名者证书。

```powershell
Get-AuthenticodeSignature -LiteralPath .\FPSTool-1.0.0.exe |
    Select-Object Status, SignerCertificate
```

仓库还配置了GitHub Actions构建来源证明。发布工作流成功运行后，该证明可用于核对发布文件来自哪个仓库、提交和工作流。Windows发布者证书则通过上面的Authenticode命令单独检查。工作流定义见[release.yml](.github/workflows/release.yml)。
