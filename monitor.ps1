# =====================================================
# monitor.ps1 - تشغيل شاشة المتابعة المباشرة
# مثال:  .\monitor.ps1 COM4        (الـ ESP32)
#        .\monitor.ps1 COM5        (الأردوينو)
# =====================================================
$port = if ($args.Count -ge 1) { $args[0] } else { 'COM4' }
$rest = @($args | Select-Object -Skip 1)
# بنستخدم Python بتاع ESP-IDF لأن فيه مكتبة pyserial جاهزة
$py = 'C:\Espressif\tools\python_env\idf5.5_py3.12_env\Scripts\python.exe'
& $py -I "$PSScriptRoot\Tools\live_monitor.py" $port 115200 @rest
