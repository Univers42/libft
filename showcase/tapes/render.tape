# Records showcase/bin/render. Run from showcase/: vhs tapes/render.tape
Output media/render.mp4
Output media/render.gif

Set Shell "bash"
Set FontSize 15
Set Width 1300
Set Height 1130
Set Padding 24
Set Theme "Catppuccin Mocha"
Set TypingSpeed 45ms

Hide
Type "export PS1='$ ' && clear"
Enter
Show

Sleep 400ms
Type "./bin/render"
Sleep 400ms
Enter
Sleep 11s
Screenshot media/render.png
Sleep 1s
