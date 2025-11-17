Max Hemeon
M4OEP Dropper Game!

I needed to install freetype for this program. 
The program Dropper Game is a cloned repository from the guided project Runner.
In hindsight, I should've used Confetti button, as it already had the code neccesary 
to run freetype, and I had a lot of trouble transferring it over. Dropper Game has 3 
screens, start, play, over. Start displays A screen that says "Press s to start" and using 
the s key moves the game into the play screen. The play screen uses the mountain, cloud and grass visuals
from Runner, but I have removed the buildings as it clogs the screen. A "Drop" is a rectangle object 
that is randomly sized and randomly dropped on the X axis of the top of the screen. The user is a smaller rectangle
that can move along the bottom of the screen using the arrow keys. If the user overlaps the drop, you score 1 point,
and catch the object. If the user does not successfully catch the drop, you will lose one of your 3 lives that 
are displayed as heart objects (made with heart.cpp and heart.h). Once you lose your last life, all hearts will be gone,
and your lives = 0. This transitions into the over screen, which displays your final score. Your current score is also shown 
under your hearts in the play screen.

The only possible bug I could forsee right now is that, if the score count exceeds 1000, it may cause the text to 
exceed the left boundary of the screen and cause the score to become invisible. Because I do not forsee a player reaching 
1000 score, I would not categorize this as a code-breaking bug.

With more time on this project, I could improve the quality of the drop and user features, as they are not perfect. I could 
also add a mouse input feature, maybe one that could give you extra lives? The background could also be improved. 

Rubric grades
Main program complexity and usability (40)
Interactivity of program (20)
User experience (20)
Code Organization (20)
Maybe bonus for my hard work on the hearts :)
Style (0)
Video(0)
For lifespan, I created an inital repository titled M4OEP-mhemeon before the 7 days, but I cloned graphics starter intially, 
but did not like what it gave me so instead i switched to runner, which is why this is called M4OEP--mhemeon. I would like credit for this 
but I understand if you cannot :) Thanks, Max.
