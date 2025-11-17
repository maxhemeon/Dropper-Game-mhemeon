Max Hemeon

Github Repository for Career Prep


This project is called Dropper Game. It is a graphics oriented C++ dominant project that uses many rendered objects and lots of various C++ knowledge throughout the code.Dropper Game has 3 screens, start, play, over. Start displays A screen that says "Press s to start" and using 
the s key moves the game into the play screen. The play screen uses the mountain, cloud and grass visuals. A "Drop" is a rectangle object that is randomly sized and randomly dropped on the X axis of the top of the screen. The user is a smaller rectangle
that can move along the bottom of the screen using the arrow keys. If the user overlaps the drop, you score 1 point,
and catch the object. If the user does not successfully catch the drop, you will lose one of your 3 lives that 
are displayed as heart objects (made with heart.cpp and heart.h). Once you lose your last life, all hearts will be gone,
and your lives = 0. This transitions into the over screen, which displays your final score. Your current score is also shown 
under your hearts in the play screen.

There is a substantial amount of code in this project that is not my own. Lisa Dion, my professor, created a majority of the starter code mentioned above(Runner and Confetti Button). Specifically, the code that I was responsible for was the heart classes, a lot of the graphics implementation in engine.cpp, the setRotation method for the triangle, as well as creating the user and the drops themselves. 



