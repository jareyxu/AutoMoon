# AutoMoon

单击任务栏里的太阳或月亮，在 Windows 深色和浅色模式之间切换。

AutoMoon 使用 C 和 Win32 API 编写，适用于 Windows 10 / 11 x64。无需安装、管理员权限或额外运行库。程序不会联网。

## 使用方法

按照下方步骤构建后，双击 `AutoMoon.exe`。程序直接进入系统托盘，默认不随系统启动。

- **太阳**表示 Windows 当前使用浅色模式，**月亮**表示深色模式。
- **左键单击**图标，同时切换 Windows 和支持跟随系统主题的应用。部分应用需要重新打开才能生效。
- **右键单击**图标，勾选「开机自动启动」，下次登录当前 Windows 账户时会自动运行。再次单击可取消。移动程序后，请在新位置重新勾选。
- 选择「退出 AutoMoon」可关闭程序，保留主题和自启动设置。

如果图标被 Windows 收起，可以点任务栏右下角的 **∧**，把图标拖到时钟旁。

如果原先使用自定义配色，图标以 Windows 模式为准。首次切换后，Windows 和应用将使用相同的模式。程序只在切换时写入当前用户的 `SystemUsesLightTheme` 和 `AppsUseLightTheme` 值。

启用自启动时，程序会将自己的路径写入当前用户的 `HKCU\Software\Microsoft\Windows\CurrentVersion\Run` 下的 `AutoMoon` 项。要卸载，请先取消勾选「开机自动启动」，退出后删除可执行文件。

## 从源码构建

在 Windows 上下载并解压 [Zig 0.14.1 x64](https://ziglang.org/download/0.14.1/zig-x86_64-windows-0.14.1.zip)。如果项目目录中的 AutoMoon 正在运行，请先退出。打开 PowerShell，将下面的路径换成实际的 Zig 路径。

```powershell
git clone https://github.com/jareyxu/AutoMoon.git
cd AutoMoon
.\build.ps1 -Zig 'C:\path\to\zig.exe'
```

如果 Zig 已在 PATH 中，直接运行 `.\build.ps1` 即可。输出的 `AutoMoon.exe` 已内嵌两套图标，可以单独复制使用。

## 许可证

[MIT](LICENSE) © 2026 jareyxu
