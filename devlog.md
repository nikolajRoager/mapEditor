Day 0 15-12-2025, workload 6 hours 
====

Plan
----

* We need to at least be able to add and display bases, with the right colour and maybe with a flag, Done

* Add option to select base by right-clicking (add highlight to base), Done

* Start working on the architecture of the UI, Done

* Load a selection of countries in Europe and North Africa, and the middle east, Done

* Try to add: uiTexture, uiTextline, uiLineList, maybe add uiButton, Done

Work
----
I am able to display bases, yet I am missing a way of placing them down, I have only loaded Denmark, Norway and Sweden

The UI system is working beautifully, I have both text, textures listLines and buttons

Issues
-----
If the program throws an exception while loading, some textures  (like ball in water, base, uiBackground, or the buttons) are not properly disposed off

day 1 16-12-2025, workload 6 hours
===============

plan
----
* Get the program working on Windows OS, Done, I also had to fixe the texture unloading issue

* Add the option to create bases with shift+click, Done

* Select bases with right-click and open up another menu (goes into edit base mode). Done

* Edit base income, ownership, and have option to delete base. Done

* Have option to name bases and provinces, that might be difficult, Done, that was easy.

* Consider how to get cores to work, maybe there should only be one core owner. Done, but didn't add option to change it

* Add a bunch of new countries and automatic country loading. Failed

work
---
I had some time to work, because I was waiting for a meeting call which, of course, never came.

I can now add bases, and edit some aspects of the bases.

day 2 17-12-2025, workload 9 hours, mainly adding countries
=============

plan
----
* Make base icon bigger, Done, (but I liked the smaller icons better)

* Add option to change core and owner from edit menu Done (but multiple cores are clearly needed Romania should core Moldova) (correction, single cores are more realistic)

* Add ability to view longitude/latitude of mouse. Done

* Add all countries and automatic country loading: Failed, I added most, but I am still missing 15 countries, and didn't get to loading


Work
----
I mainly added countries, the entire day, there are a lot of countries in Europe, seriously a lot

Issues
-----
Political issue: the game needs to support multiple CORE owners: example, Both Libyan governments need to core all of Libya

Correction, NO, I think single cores is more realistic. Instead there need to be unique events to gain cores

day 2.5 18-12-2025, workload 4 hours (half day)
=============

plan
----
* Make base icons smaller again, Done.

* Add the remaining countries, and automatic loading (ALMOST done)

* Add option to delete base (Failed)

* Add ability to save and load (Failed)

Work
----
I added almost all countries, and the option to load.
Loading is problematic due to SDL texture threading issues, I had a lot of crash bugs before I settled on sub-optimal single thread loading.

Issues
------
I need to multithread country loading, multithreading SDL texture loading is not possible, I need to seperate loading from finalization

day 3.5 19-12-2025, workload 
=============

plan
----
* Add the remaining countries (Done)

* Add ability to set neighbours (Done)

* Add ability to save and load (Done)

* Add display of core as well as owner (Failed, I completely forgot)

* Get a better font and fix issues rendering  (Done, Atkinson Hyperlegible must be the best)

* Start thinking about which cities to add (Oh my god, there are a lot of cities in Europe)

Work
----
Oh my god, there are a lot of cities in europe, like really a lot, I thought using 100000 population as a cut-of was a good idea, but there are hundreds of cities above that population.

I think there is nothing for it, I will just have to spend forever adding cities ... well, that is what I created this program for

Oh, I also got loading and saving working, and added the option to declare neighbours ... but I am going to only do that later, right now, I have hundreds of cities to add.

On a further thought, I won't commit to the 100000 limit everywhere, I will adjust it up or down for densely or sparsely populated regions

Issues
------
I need to multithread country loading, multithreading SDL texture loading is not possible, I need to seperate loading from finalization

Fix Turkey missing ball