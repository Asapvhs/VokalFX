; VokalFX - Inno Setup kurulum scripti
[Setup]
AppId={{B7E3A1C2-5D4F-4A8B-9C61-3F2E8D7A9B10}
AppName=VokalFX
AppVersion=1.0.0
AppPublisher=VokalFX
DefaultDirName={autopf}\VokalFX
DisableDirPage=yes
DisableProgramGroupPage=yes
OutputDir=Output
OutputBaseFilename=VokalFX_Setup
Compression=lzma2
SolidCompression=yes
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
PrivilegesRequired=admin
WizardStyle=modern

[Files]
; VST3 plugini standart VST3 klasorune kurulur (FL Studio burayi otomatik tarar)
Source: "..\build\VokalFX_artefacts\Release\VST3\VokalFX.vst3\*"; \
    DestDir: "{commoncf64}\VST3\VokalFX.vst3"; Flags: recursesubdirs createallsubdirs ignoreversion

[Messages]
FinishedLabel=VokalFX kuruldu.%n%nFL Studio'da: Options > Manage plugins > "Find plugins" (veya Verify plugins) ile yeniden tarama yapin. Plugin "Installed > Effects" altinda gorunur.
