# Snakes and Ladders — C++ Coursework Project

A Programming Fundamentals coursework project originally developed as a Windows Console application in C++ and recreated as a playable browser game using HTML, CSS, and Vanilla JavaScript.

## Features

- One to four local players
- Serpentine 10×10 board numbered from 1 to 100
- Animated six-sided dice
- Fixed snakes and ladders matching the original coursework
- Exact-roll requirement for square 100
- Player-position tracking
- Responsive browser interface
- Prominent winner message
- Match activity log

## Repository structure

```text
cpp/
  BSCS25040_FinalProject.cpp
  original/BSCS25040_FinalProject_original.cpp
docs/
  feature-parity.md
  fixes.md
index.html
styles.css
app.js
vercel.json
```

## Run the browser version

Open `index.html` through a local static server, or deploy the repository root to Vercel.

## Run the C++ version

The console version uses Windows-specific headers and console APIs. Compile it on Windows using a compatible C++ compiler.

## Repository link

After creating the public GitHub repository, set `REPOSITORY_URL` near the top of `app.js`.
