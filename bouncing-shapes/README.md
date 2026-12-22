# Bouncing Shapes (Circle and Rectangle for now)

## About
From making games with AI to learning the basic of C++ for game development. This "mini game" allows you to observe shapes bouncing on a window, super fun right? Right... but not just that! The game also allows you to adjust the shapes as will! (well you can only change their name, color, size and speed for now). For anyone who is bored or wants something moving on your screen while working, trust me(don't) this is the game that you are looking for.

## How to run
Yes the game is extremely simple but it's a pain in the ass to setup. But don't worry I'll walk you through what I've experienced.\

For Visual Studio Code users:\
    1. Download MSYS2: https://www.msys2.org (msys2-x86_64-20261216.exe).\
    2. Run the installer and set up the UCRT64 environment, the installer will walk you through.\
    3. Run MSYS2, in it's terminal, enter this:\
        pacman -S mingw-w64-ucrt-x86_64-gcc (to install C++ compiler),\
    then\
        pacman -S mingw-w64-ucrt-x86_64-sfml (to install SFML library).\
    4. Press Windows key and type environment variables and choose Edit the system environment variables.\
    5. In that window, click *Environment Variables...* at the bottom. In the top box (User variables), select the row named *Path*.\
    6. Click *Edit...*, then *New* and paste C:\msys64\ucrt64\bin. Don't forget to click *OK* on all three windows to save.\
    7. Restart VS Code(if you have it on). Remember to download C\C++ Extension on VS Code.\
    8. Go to github.com/ocornut/imgui, open *Release*, and download a 1.91.x version.\
    9. Unzipped the folder and copy it into the same folder as bouncing-shapes folder (not inside bouncing-shapes). \
    10. Go to github.com/SFML/imgui-sfml and download the newest version. Copy these 4 files:\
        imgui-SFML.cpp\
        imgui-SFML.h\
        imgui-SFML_export.h\
        imconfig-SFML.h\
    and place them into imgui folder.\
    11. Open imconfig-SFML.h, copy its contents, and paste them near the bottom of imconfig.h\
    12. FINALLY and finally, we get to run this triple A game. Ctrl + Shift + B to compile main.cpp and type .\game.exe to run the game.\

## How to use config.txt
To create/change anything, type its keyword at the end of every line. For this version, there are 4 keywords: Window, Font, Circle and Rectangle.\

What you should type for each keyword:\

Window Width Height\

Font FontName Size ColorR ColorG ColorB\

Circle Name PositionX PositionY VelocityX VelocityY ColorR ColorG ColorB Radius\

Rectangle Name PositionX PositionY VelocityX VelocityY ColorR ColorG ColorB Width Height\

## Conclusion
I've learned a lot even from a very basic game like this. My next step is to dive deeper into C++ so that I can fully disclose its fundamental before starting with game engines like Unity, Unreal or GoDot.
