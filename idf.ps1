# =====================================================
# idf.ps1 - سكريبت مساعد لتشغيل أوامر ESP-IDF من أي مكان
# أول كلمة = فولدر المشروع، والباقي بيروح لـ idf.py زي ما هو
# مثال:  .\idf.ps1 Tests\Microphone_Test build
#        .\idf.ps1 Tests\Microphone_Test -p COM4 flash
# (مفيش param() هنا عشان PowerShell ميفهمش -p على إنها اختصار لحاجة تانية)
# =====================================================
if ($args.Count -lt 1) { Write-Host "Usage: .\idf.ps1 <project folder> <idf.py arguments>"; exit 1 }
$Project = $args[0]
$IdfArgs = @($args | Select-Object -Skip 1)

$ErrorActionPreference = 'Stop'
$env:IDF_PATH       = 'C:\Espressif\frameworks\esp-idf-v5.5.6'
$env:IDF_TOOLS_PATH = 'C:\Espressif\tools'

# بنستخدم Python 3.12 (مش نسخة الـ Store) عشان بيئة ESP-IDF اتعملت بيها
$py312 = "$env:LOCALAPPDATA\Programs\Python\Python312"
$env:PATH = "$py312;$py312\Scripts;$env:PATH"
$pyenv = Get-ChildItem "$env:IDF_TOOLS_PATH\python_env" -Directory |
         Where-Object Name -like 'idf5.5_py3.12*' | Select-Object -First 1
if ($pyenv) { $env:IDF_PYTHON_ENV_PATH = $pyenv.FullName }

# تحميل متغيرات بيئة ESP-IDF (الكومبايلر، CMake، Ninja، ...)
. "$env:IDF_PATH\export.ps1" | Out-Null

$projDir = Join-Path $PSScriptRoot $Project
idf.py -C $projDir @IdfArgs
exit $LASTEXITCODE
