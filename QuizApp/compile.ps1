$files = @("main.cpp", "core/QuestionManager.cpp", "core/QuizEngine.cpp", "core/ScoreManager.cpp", "filehandling/FileManager.cpp", "gui/MainWindow.cpp")
foreach ($f in $files) {
    Write-Host "Compiling $f..."
    $obj = $f.Replace(".cpp", ".o").Replace("core/", "").Replace("gui/", "").Replace("filehandling/", "")
    # Actually just output to current dim for .o
    $cmd = "g++ -c -DUNICODE -D_UNICODE $f"
    Invoke-Expression $cmd
    if ($LASTEXITCODE -ne 0) { 
        Write-Host "Failed to compile $f"
        exit 1 
    }
}
Write-Host "Linking..."
g++ -o QuizApp.exe *.o -lgdi32 -luser32 -lkernel32 -lcomctl32 -lcomdlg32
