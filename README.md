[![Review Assignment Due Date](https://classroom.github.com/assets/deadline-readme-button-22041afd0340ce965d47ae6ef1cefeee28c7c493a6346c4f15d667ab976d596c.svg)](https://classroom.github.com/a/wuMZceSL)
#MGP_2425
This is your Assignment Repository for Mechanics and Gameplay

##Details
Thomas Brien
24775169

Video Link:
https://stummuac-my.sharepoint.com/:v:/g/personal/24775169_stu_mmu_ac_uk/EZAn3QNLRHNBs5MRC0R0KMIBmkaFfXCBaCxWPZtWa8TsGw?nav=eyJyZWZlcnJhbEluZm8iOnsicmVmZXJyYWxBcHAiOiJPbmVEcml2ZUZvckJ1c2luZXNzIiwicmVmZXJyYWxBcHBQbGF0Zm9ybSI6IldlYiIsInJlZmVycmFsTW9kZSI6InZpZXciLCJyZWZlcnJhbFZpZXciOiJNeUZpbGVzTGlua0NvcHkifX0&e=WkMMBL##Mechanic

Brief mechanic description
My mechanic is a stealth system. The player has the ability to crouch to decrease the chance of being spotted. There is an enemy which randomly patrols around the map. When the player walking into the view distance of the enemy a progress bar updates above the enemy indicating detection, when the player has been detected the enemy will chase the player until the player remains out of sight for a set time.

Controls:
Movement - WASD
Look - Mouse
Crouch - Left Control
Jump - Space

Settings:
In the EnemyAIController.h Script there are settings for the enemy patrol and detection.
Under '//Pause Timer' there is a variable WaitTime which is how long the enemy waits in before moving to its next patrol point.
Under '//Detection' the variable BaseDetectionTime can be changed to modify how long it takes to detect the player

Key Areas: 
The enemy perception of the player

##References
Used for the UI: https://youtu.be/i8NM4qtsrpo?si=xdP-Se_Vaa1RjNrg
Used for the perception component https://youtu.be/c3DxMukF8UI?si=3vLnidWuDKh5J5TD
