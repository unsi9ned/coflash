@echo off
set VERSION=1.4.10
set EXE=coflash.exe
set YEAR_START=2025
set YEAR_END=2026
set VENDOR=HamLab
set WEBSITE=hamlab.net

:: Версия по адресу 0x688C4 (16 байт)
powershell "$v='%VERSION%';$b=[System.IO.File]::ReadAllBytes('%EXE%');$o=0x688C4;0..15|%%{$b[$o+$_]=0};[byte[]]$vb=[System.Text.Encoding]::ASCII.GetBytes($v);0..14|%%{if($_-lt$vb.Length){$b[$o+$_]=$vb[$_]}};$b[$o+15]=0;[System.IO.File]::WriteAllBytes('%EXE%',$b);echo 'Version at 0x688C4: Done'"

:: Версия по адресу 0x6750C (12 байт)
powershell "$v='%VERSION%';$b=[System.IO.File]::ReadAllBytes('%EXE%');$o=0x6750C;0..11|%%{$b[$o+$_]=0};[byte[]]$vb=[System.Text.Encoding]::ASCII.GetBytes($v);0..10|%%{if($_-lt$vb.Length){$b[$o+$_]=$vb[$_]}};$b[$o+11]=0;[System.IO.File]::WriteAllBytes('%EXE%',$b);echo 'Version at 0x6750C: Done'"

:: Год начала разработки: 2025 по адресу 0x68481
powershell "$b=[System.IO.File]::ReadAllBytes('%EXE%');$o=0x68481;[byte[]]$y=[System.Text.Encoding]::ASCII.GetBytes('%YEAR_START%');0..3|%%{$b[$o+$_]=$y[$_]};[System.IO.File]::WriteAllBytes('%EXE%',$b);echo 'Start year %YEAR_START% at 0x68481: Done'"

:: Год окончания разработки: 2026 по адресу 0x68486
powershell "$b=[System.IO.File]::ReadAllBytes('%EXE%');$o=0x68486;[byte[]]$y=[System.Text.Encoding]::ASCII.GetBytes('%YEAR_END%');0..3|%%{$b[$o+$_]=$y[$_]};[System.IO.File]::WriteAllBytes('%EXE%',$b);echo 'End year %YEAR_END% at 0x68486: Done'"

:: Вендор CooCox -> HamLab по адресу 0x6848B
powershell "$b=[System.IO.File]::ReadAllBytes('%EXE%');$o=0x6848B;[byte[]]$v=[System.Text.Encoding]::ASCII.GetBytes('%VENDOR%');0..5|%%{$b[$o+$_]=$v[$_]};[System.IO.File]::WriteAllBytes('%EXE%',$b);echo 'Vendor %VENDOR% at 0x6848B: Done'"

:: Unicode год начала (UTF-16LE): 2025 -> 32 00 30 00 32 00 35 00 по адресу 0xC26A0
powershell "$b=[System.IO.File]::ReadAllBytes('%EXE%');$o=0xC26A0;[byte[]]$y=@(0x32,0x00,0x30,0x00,0x32,0x00,0x35,0x00);0..7|%%{$b[$o+$_]=$y[$_]};[System.IO.File]::WriteAllBytes('%EXE%',$b);echo 'Unicode start year 2025 at 0xC26A0: Done'"

:: Unicode год окончания (UTF-16LE): 2026 -> 32 00 30 00 32 00 36 00 по адресу 0xC26AE
powershell "$b=[System.IO.File]::ReadAllBytes('%EXE%');$o=0xC26AE;[byte[]]$y=@(0x32,0x00,0x30,0x00,0x32,0x00,0x36,0x00);0..7|%%{$b[$o+$_]=$y[$_]};[System.IO.File]::WriteAllBytes('%EXE%',$b);echo 'Unicode end year 2026 at 0xC26AE: Done'"

:: Unicode сайт: hamlab.net -> 68 00 61 00 6D 00 6C 00 61 00 62 00 2E 00 6E 00 65 00 74 00 по адресу 0xC26B8
powershell "$b=[System.IO.File]::ReadAllBytes('%EXE%');$o=0xC26B8;[byte[]]$w=@(0x68,0x00,0x61,0x00,0x6D,0x00,0x6C,0x00,0x61,0x00,0x62,0x00,0x2E,0x00,0x6E,0x00,0x65,0x00,0x74,0x00);0..19|%%{$b[$o+$_]=$w[$_]};[System.IO.File]::WriteAllBytes('%EXE%',$b);echo 'Unicode website %WEBSITE% at 0xC26B8: Done'"

echo All patches applied successfully!