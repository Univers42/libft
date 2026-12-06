# Records showcase/bin/signals. Run from showcase/: vhs tapes/signals.tape
Output media/signals.mp4
Output media/signals.gif

Set Shell "bash"
Set FontSize 15
Set Width 1300
Set Height 560
Set Padding 24
Set Theme "Catppuccin Mocha"
Set TypingSpeed 45ms

Hide
Type "export PS1='$ ' && clear"
Enter
Show

Sleep 400ms
Type "./bin/signals"
Sleep 400ms
Enter
Sleep 3s
Screenshot media/signals.png
Sleep 1s
