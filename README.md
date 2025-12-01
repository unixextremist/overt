# important notes 

- this is just a tiny wrapper app
- the ui is **MAJORLY** inspired by [offpunk](https://offpunk.net/)

# what is overt

- overt is a tiny cli for youtube inspired by [youtube-tui](https://github.com/Siriusmart/youtube-tui) 
- main advantages of overt are that it has a VERY small codebase which makes it better for tweaking and forking
- overt just calls mpv and ytdlp to stream youtube videos
- overt uses the invidious api for search

# building

- a c library
- a c compiler
- mpv
- yt-dlp

# gcc 

- run `gcc overt.c -o overt`

# cc 

- to build with the cc compiler and a static binary run `cc -static -O2 -o overt overt.c`

# tcc

- c compilers dont have much syntax difference `tcc -static -o overt overt.c`

# fyi

- this is very untested 
- search takes pretty long 
- streaming through yt-dlp is a lot slower than actual youtube 
- this will always be slower than actual youtube
- report any and all issues on either github or codeberg 

# extra

- you can strip the binary even further with the strip command
- this readme is 23 lines shorter than the actual code
