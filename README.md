# MirrorsEdgeOfflineUsernameMod
A mod that allows you to change the offline username that is displayed in game

# How do I use this?

first you download (or build from source) the dll file, and put it in the same folder as the MirrorsEdge.exe and then you create a new file called `user.ini` in the same folder  
this is the file where you'll set the name that'll show up in-game
```ini
[mirrors-edge]
name = "YOUR NAME HERE"
```

# Why is the dll called powrprof.dll?
I didn't want this to collide with other mods, so it seemed like a safe bet, there is a slight chance that it could cause a minor framerate decreate though (it's an extra jump instruction for all the functions in the actual powrprof.dll), but I doubt it, if it does turn out to be the case, please leave an issue and we'll figure something else out
