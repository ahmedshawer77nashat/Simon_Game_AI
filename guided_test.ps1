# =====================================================
# guided_test.ps1 - تشغيل الاختبار الموجَّه للتعرف على الألوان
# مثال:  .\guided_test.ps1 COM4
# =====================================================
$port = if ($args.Count -ge 1) { $args[0] } else { 'COM4' }
$py = 'C:\Espressif\tools\python_env\idf5.5_py3.12_env\Scripts\python.exe'
& $py -I "$PSScriptRoot\Tools\guided_voice_test.py" $port
