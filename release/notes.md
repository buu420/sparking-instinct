Sparking Instinct is a screen reader mod for **DRAGON BALL: Sparking! ZERO**. The release includes the native Reloaded II reader, Prism, and Buu420's audio descriptions for the opening and post-tutorial movie.

Version 0.2.9 restores screen reader support after the December 21 game update. If the game started without speech on 0.2.8, update Sparking Instinct before launching it again.

The reader captures visible menu changes, selections, and reader speech automatically. The log records subtitle filter decisions and silent roster states. F4 is optional. The reader keeps recent diagnostics across restarts.

This release supports **Windows x64, Steam build 27320902 (game version 3024.023.004.013.017)**. It requires the x64 [.NET 9 Desktop Runtime](https://dotnet.microsoft.com/download/dotnet/9.0), version 9.0.8 or a later .NET 9 patch. Amethyst can reuse an existing runtime or offer the Microsoft installer.

- **Amethyst** — Close the game and update or install **Sparking Instinct** from Buu420 on the Stable or Beta channel. [Buu420 catalog](https://github.com/buu420/buu-s-mods)
- **Windows ZIP** — Close the game and extract the full Windows ZIP. If you already have a standalone version, run `Uninstall.cmd` from the new ZIP first. Then run `Install.cmd`.

Start your screen reader and launch Sparking! ZERO from Steam or its desktop shortcut.

F6 reads the screen. F7 and F8 review items. F9 switches between reading all visible dialogue and skipping lines whose matching game voice is playing. Text-only story lines and lines whose voice cannot be confirmed still read automatically. F6 reviews visible dialogue in either mode. Visible battle tutorial instructions repeat every 20 seconds.

## Testing and coverage

Steam testing covered menu and stage announcements, fighter selection including Random, offline battle gauges, F6 review, subtitle filtering and the repeating Ki Charge prompt. The opening and post-tutorial descriptions are bundled. Their playback timing was not checked in this game session.

## Report a problem

If the game starts without speech, include `SparkingZeroAccess.AutoStart.log`. For a report, send `SparkingZeroAccess.Reloaded.log` from `SparkingZeroAccess-Reloaded\Logs` inside the game folder. If the report happened before the file last rotated, include `SparkingZeroAccess.Reloaded.previous-1.log` from the same folder. Include the game mode and the action you took. For a crash, include the matching Unreal crash report or Windows Application Error.

Jessica Tegner and the Sparking Zero Access contributors built the earlier reader that inspired this work. [Earlier project](https://github.com/AccessForge/SparkingZeroAccess)
