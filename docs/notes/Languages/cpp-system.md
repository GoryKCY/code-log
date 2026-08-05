system() 是什么
属性	值
来源	C 标准库<cstdlib>，不是 Windows API。Linux/Win/Mac 都能用
参数	const char*——一个 C 风格字符串
行为	把字符串扔给操作系统默认的命令解释器去执行
阻塞	程序会停在 system() 这一行，等命令执行完才继续往下走

system("cls")

它调的不是 PowerShell
Windows 上 system("cls") 的实际执行路径是：
system("cls")
  → 启动 cmd.exe /c "cls"
  → cmd.exe 解析 cls
  → cmd.exe 清屏
默认走的是 cmd.exe，不是 pwsh.exe。 这是由环境变量 COMSPEC 决定的——Windows 上 COMSPEC 默认指向 C:\Windows\System32\cmd.exe。