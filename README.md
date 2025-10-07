## 🏖️ Beach Picture in C Language

This project generates a colorful beach scene saved as a PPM image, drawn pixel by pixel using the C programming language.

## 🌅 Overview

The program builds a complete beach landscape from scratch, including:

A sunset sky with color gradients

The sun

The sea with waves and reflections

The sand

Boats, fish, and birds

A palm tree, umbrella, ukulele, cooler, towels, and a surfboard

Each element is drawn manually using low-level pixel manipulation, Bézier curves, and custom drawing functions.

## 🧠 How It Works

The program defines multiple SURFACE structures representing image buffers.

Each object (sun, sea, palm tree, etc.) is drawn using functions such as:

tracer_ligne() – draws straight lines

bezier() – draws smooth curves

remplissage() – fills areas with color

ppm_write() – exports the final image to a .ppm file

The final rendered image is saved as Beach.ppm in the project folder.

## 🎨 Example Elements

Some of the implemented drawing functions include:

coucher_soleil() → draws the sky gradient

dessine_soleil() → creates the sun

mer() → generates the sea with waves

poissons() → adds small fishes

bateau() → draws boats with sails

palmier() → draws a palm tree

planche_surf() → draws a surfboard

filtre() → applies a soft filter for smoother edges

## 🧰 Technologies & Language

C Language

PPM (Portable Pixmap Format) for image output

Custom pixel-level drawing functions

## 📸 Result
<p align="center"> <img src="Beach.jpg" alt="Generated beach scene" width="30%"> </p>


## 
Here you can find more of my projects : https://github.com/themissellier/My-projects
