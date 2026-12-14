# AutoMoon

单击任务栏里的太阳或月亮，在 Windows 深色和浅色模式之间切换。

**[直接下载 AutoMoon.exe](https://github.com/jareyxu/AutoMoon/releases/latest/download/AutoMoon.exe)** · [查看版本说明](https://github.com/jareyxu/AutoMoon/releases/latest)

适用于 **Windows 10 / 11（64 位 x64）**。只需一个文件，无需安装、编译或管理员权限。程序不会联网。

## 下载后怎么用

1. 点击上方的「直接下载 AutoMoon.exe」，把文件保存到一个打算长期保留的文件夹。
2. 双击 `AutoMoon.exe`。程序没有主窗口，启动后会在任务栏右下角显示太阳或月亮。
3. 单击图标切换模式。如果没看到图标，点时钟旁的 **∧** 展开隐藏图标，再把它拖到时钟旁即可。

如果从 GitHub 的 Releases 页面下载，请在 **Assets** 下选择 `AutoMoon.exe`。`Source code` 是给开发者使用的源码压缩包。

## 托盘图标和菜单

- **太阳**表示 Windows 当前使用浅色模式，**月亮**表示深色模式。
- **左键单击**图标，同时切换 Windows 和支持跟随系统主题的应用。部分应用需要重新打开才能生效。
- **右键单击**图标，勾选「开机自动启动」，下次登录当前 Windows 账户时会自动运行。此选项默认关闭。再次单击可取消。移动程序后，请在新位置重新勾选。
- 选择「退出 AutoMoon」可关闭程序，保留主题和自启动设置。

要卸载，请先取消勾选「开机自动启动」，退出后删除 `AutoMoon.exe`。

## 程序会修改哪些设置

如果原先使用自定义配色，图标以 Windows 模式为准。首次切换后，Windows 和应用将使用相同的模式。程序只在切换时写入当前用户的 `SystemUsesLightTheme` 和 `AppsUseLightTheme` 值。

启用自启动时，程序会将自己的路径写入当前用户的 `HKCU\Software\Microsoft\Windows\CurrentVersion\Run` 下的 `AutoMoon` 项。

## 从源码构建（开发者可选）

AutoMoon 使用 C 和 Win32 API 编写。

在 Windows 上下载并解压 [Zig 0.14.1 x64](https://ziglang.org/download/0.14.1/zig-x86_64-windows-0.14.1.zip)。如果项目目录中的 AutoMoon 正在运行，请先退出。打开 PowerShell，将下面的路径换成实际的 Zig 路径。

```powershell
git clone https://github.com/jareyxu/AutoMoon.git
cd AutoMoon
.\build.ps1 -Zig 'C:\path\to\zig.exe'
```

如果 Zig 已在 PATH 中，直接运行 `.\build.ps1` 即可。输出的 `AutoMoon.exe` 已内嵌两套图标，可以单独复制使用。

## 许可证

[MIT](LICENSE) © 2026 jareyxu
