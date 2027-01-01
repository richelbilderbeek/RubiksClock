<!-- markdownlint-disable MD013 --><!-- Tables cannot be split up over lines, hence will break 80 characters per line -->

# Requirements

These are the requirements of Rubik's Clock.
The status of a requirement is 'Done' or 'To do'.
Its proof links to the proof that it is done, or to its GitHub issue.

## 1. Requirements

The requirements of these requirements.

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R1.1 | All requirements are kept in `docs/requirements.md`, in a table for each section | Done | [1](https://github.com/richelbilderbeek/RubiksClock/blob/main/rubiksclock_test.cpp#L233) |
| R1.1.1 | A table of requirements has the columns 'ID' (such as `R1.1`), 'Requirement' (its text), 'Status' and 'Proof' | Done | [1](https://github.com/richelbilderbeek/RubiksClock/blob/main/rubiksclock_test.cpp#L241) |
| R1.1.2 | The status of a requirement is 'Done' or 'To do' | Done | [1](https://github.com/richelbilderbeek/RubiksClock/blob/main/rubiksclock_test.cpp#L250) |
| R1.1.3 | The 'Proof' column links to one or more pieces of proof that the requirement is done: a test in the code, a screenshot or a GitHub issue that has been closed with success | Done | [1](https://github.com/richelbilderbeek/RubiksClock/blob/main/rubiksclock_test.cpp#L259) |
| R1.1.4 | The pieces of proof are numbered, e.g. '1, 2, 3' | Done | [1](https://github.com/richelbilderbeek/RubiksClock/blob/main/rubiksclock_test.cpp#L273) |
| R1.1.5 | The proof for a requirement with the 'To do' status always links to a GitHub issue | Done | [1](https://github.com/richelbilderbeek/RubiksClock/blob/main/rubiksclock_test.cpp#L286) |
| R1.2 | Each requirement has a number, `Ra.b`, where `a` is its section and `b` its place in the section (and `Ra.b.c` for a part of a requirement) | Done | [1](https://github.com/richelbilderbeek/RubiksClock/blob/main/rubiksclock_test.cpp#L295) |
| R1.2.1 | Each requirement that is done, and can be tested by code, is tested by one minimal test, of which the documentation says which requirement it tests, such as `/// Tests R1.2: ...` | Done | [1](https://github.com/richelbilderbeek/RubiksClock/blob/main/rubiksclock_test.cpp#L305) |
| R1.3 | The section headings are numbered successively, starting at 1, such as '1. Requirements'. The requirements of a section start with the number of their section, such as `R1.`, and are numbered successively, as are their parts | Done | [1](https://github.com/richelbilderbeek/RubiksClock/blob/main/rubiksclock_test.cpp#L320) |
| R1.4 | When a requirement mentions another section, such as [the screen](#4-screen) or [the website](#8-website), it links to that section | Done | [1](https://github.com/richelbilderbeek/RubiksClock/blob/main/rubiksclock_test.cpp#L345) |

## 2. Game

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R2.1 | Rubik's Clock is a simulation of the Rubik's Clock puzzle | Done | [1](https://github.com/richelbilderbeek/RubiksClock/blob/main/rubiksclock_test.cpp#L371) |
| R2.2 | The goal is to make all eighteen dials point up, to 12 o'clock | Done | [1](https://github.com/richelbilderbeek/RubiksClock/blob/main/rubiksclock_test.cpp#L377) |
| R2.3 | The game is played by clicking with the mouse | Done | [1](https://github.com/richelbilderbeek/RubiksClock/blob/main/rubiksclock_test.cpp#L393) |
| R2.4 | The goal of the game is to be simple and fun and not too serious | Done | [1](screenshots/RubiksClock_3_1.png) |

## 3. Rules

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R3.1 | The clock has two sides, with nine dials each. There are four pegs, which go through the clock, and four wheels: one at each corner | Done | [1](https://github.com/richelbilderbeek/RubiksClock/blob/main/rubiksclock_test.cpp#L406) |
| R3.2 | A peg that is pushed in at one side, sticks out at the other side | Done | [1](https://github.com/richelbilderbeek/RubiksClock/blob/main/rubiksclock_test.cpp#L427) |
| R3.3 | Turning a wheel turns its corner dial by one hour. At the other side, it turns in the other direction | Done | [1](https://github.com/richelbilderbeek/RubiksClock/blob/main/rubiksclock_test.cpp#L441) |
| R3.4 | A wheel with a peg that sticks out also turns the four dials around that peg, and the four dials around every other peg that sticks out at the same side | Done | [1](https://github.com/richelbilderbeek/RubiksClock/blob/main/rubiksclock_test.cpp#L460) |
| R3.5 | A new game starts with a scrambled clock | Done | [1](https://github.com/richelbilderbeek/RubiksClock/blob/main/rubiksclock_test.cpp#L489) |
| R3.6 | The clock is solved when all dials at both sides point up | Done | [1](https://github.com/richelbilderbeek/RubiksClock/blob/main/rubiksclock_test.cpp#L503) |

## 4. Screen

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R4.1 | The game starts with a menu that has the buttons 'Start', 'About' and 'Quit' | Done | [1](https://github.com/richelbilderbeek/RubiksClock/blob/main/rubiksclock_test.cpp#L521), [2](screenshots/RubiksClockMenu_3_1.png) |
| R4.2 | Clicking on a corner dial turns it clockwise. Right-clicking or Shift-clicking turns it counter-clockwise. Clicking on a peg pushes or pulls it | Done | [1](https://github.com/richelbilderbeek/RubiksClock/blob/main/rubiksclock_test.cpp#L536) |
| R4.3 | Each dial has a black hand and a red mark at 12 o'clock. A peg that sticks out is yellow, a peg that is pushed in is small and dark | Done | [1](https://github.com/richelbilderbeek/RubiksClock/blob/main/rubiksclock_test.cpp#L574), [2](screenshots/RubiksClock_3_1.png) |
| R4.4 | Clicking 'Flip' shows the other side of the clock, which has a darker color | Done | [1](https://github.com/richelbilderbeek/RubiksClock/blob/main/rubiksclock_test.cpp#L603) |
| R4.5 | Clicking 'Scramble' scrambles the clock | Done | [1](https://github.com/richelbilderbeek/RubiksClock/blob/main/rubiksclock_test.cpp#L619) |
| R4.6 | The text above the clock shows which side is shown and if the clock is solved | Done | [1](https://github.com/richelbilderbeek/RubiksClock/blob/main/rubiksclock_test.cpp#L630), [2](screenshots/RubiksClock_3_1.png) |
| R4.7 | The clock scales to the size of the window | Done | [1](https://github.com/richelbilderbeek/RubiksClock/blob/main/rubiksclock_test.cpp#L643) |
| R4.8 | Pressing Escape goes back to the menu | Done | [1](https://github.com/richelbilderbeek/RubiksClock/blob/main/rubiksclock_test.cpp#L657) |
| R4.9 | 'About' shows the version of the game, its history and its license | Done | [1](https://github.com/richelbilderbeek/RubiksClock/blob/main/rubiksclock_test.cpp#L668) |

## 5. Technical

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R5.1 | The code is at <https://github.com/richelbilderbeek/RubiksClock> | Done | [1](https://github.com/richelbilderbeek/RubiksClock/blob/main/rubiksclock_test.cpp#L683) |
| R5.2 | Written in C++17 | Done | [1](https://github.com/richelbilderbeek/RubiksClock/blob/main/rubiksclock_test.cpp#L689) |
| R5.3 | The game uses Qt 6 | Done | [1](https://github.com/richelbilderbeek/RubiksClock/blob/main/rubiksclock_test.cpp#L695) |
| R5.4 | The game is free software, with the GPL 3.0 license | Done | [1](https://github.com/richelbilderbeek/RubiksClock/blob/main/rubiksclock_test.cpp#L702) |
| R5.5 | Rubik's Clock has a 100% code coverage | Done | [1](https://github.com/richelbilderbeek/RubiksClock/blob/main/rubiksclock_test.cpp#L709) |
| R5.6 | Each requirement that can be tested by code, must be tested by code. Such requirements provide proof by a direct link to the test with which the requirement is tested | Done | [1](https://github.com/richelbilderbeek/RubiksClock/blob/main/rubiksclock_test.cpp#L728) |

## 6. Platforms and release

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R6.1 | The game is cross-platform: it runs on Linux and Windows | Done | [1](https://github.com/richelbilderbeek/RubiksClock/blob/main/rubiksclock_test.cpp#L742) |
| R6.2 | The Windows version can be downloaded and runs without installing Qt | Done | [1](https://github.com/richelbilderbeek/RubiksClock/blob/main/rubiksclock_test.cpp#L749) |
| R6.3 | The game can be played in a web browser | Done | [1](https://github.com/richelbilderbeek/RubiksClock/blob/main/rubiksclock_test.cpp#L756) |
| R6.4 | The game can be played on [itch.io](https://richelbilderbeek.itch.io/rubiks-clock) | Done | [1](https://github.com/richelbilderbeek/RubiksClock/blob/main/rubiksclock_test.cpp#L763) |
| R6.5 | Every change to the game is uploaded to itch.io automatically | Done | [1](https://github.com/richelbilderbeek/RubiksClock/blob/main/rubiksclock_test.cpp#L769) |
| R6.6 | The game can be downloaded as a Debian package, for Debian 13 and Ubuntu 24.04 or newer | Done | [1](https://github.com/richelbilderbeek/RubiksClock/blob/main/rubiksclock_test.cpp#L776) |

## 7. Continuous integration

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R7.1 | A CI script checks that the game builds and that its tests pass | Done | [1](https://github.com/richelbilderbeek/RubiksClock/blob/main/rubiksclock_test.cpp#L784) |
| R7.2 | A CI script checks that the code coverage is 100% | Done | [1](https://github.com/richelbilderbeek/RubiksClock/blob/main/rubiksclock_test.cpp#L791) |
| R7.3 | A CI script checks that the desktop versions start and keep running | Done | [1](https://github.com/richelbilderbeek/RubiksClock/blob/main/rubiksclock_test.cpp#L797) |
| R7.4 | A CI script checks that the browser version works, by playing it in a browser | Done | [1](https://github.com/richelbilderbeek/RubiksClock/blob/main/rubiksclock_test.cpp#L803) |
| R7.5 | A CI script checks the style of all Markdown files | Done | [1](https://github.com/richelbilderbeek/RubiksClock/blob/main/rubiksclock_test.cpp#L809) |
| R7.6 | A CI script checks the spelling of all Markdown files | Done | [1](https://github.com/richelbilderbeek/RubiksClock/blob/main/rubiksclock_test.cpp#L815) |
| R7.7 | A CI script checks for broken links | Done | [1](https://github.com/richelbilderbeek/RubiksClock/blob/main/rubiksclock_test.cpp#L821) |
| R7.8 | A CI script checks that the Debian package installs, runs and uninstalls on clean Debian and Ubuntu systems | Done | [1](https://github.com/richelbilderbeek/RubiksClock/blob/main/rubiksclock_test.cpp#L827) |
| R7.9 | The game's code coverage is displayed as a badge in the root `README.md` file | Done | [1](https://github.com/richelbilderbeek/RubiksClock/blob/main/rubiksclock_test.cpp#L838) |

## 8. Website

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R8.1 | There is a Zensical website about the game, that is updated by a CI script | Done | [1](https://github.com/richelbilderbeek/RubiksClock/blob/main/rubiksclock_test.cpp#L846) |
| R8.2 | The 'Play' page has the game, playable in the browser | Done | [1](https://github.com/richelbilderbeek/RubiksClock/blob/main/rubiksclock_test.cpp#L853) |
| R8.3 | The 'Devlog' page has the posts of the devlog on itch.io, newest first | Done | [1](https://github.com/richelbilderbeek/RubiksClock/blob/main/rubiksclock_test.cpp#L860) |
| R8.4 | The visitors of each page are counted with GoatCounter, without using cookies | Done | [1](https://github.com/richelbilderbeek/RubiksClock/blob/main/rubiksclock_test.cpp#L868) |
| R8.5 | The website has a page called 'Screenshots', which shows screenshots of new features in later releases | Done | [1](https://github.com/richelbilderbeek/RubiksClock/blob/main/rubiksclock_test.cpp#L875), [2](screenshots/RubiksClock_3_1.png) |
| R8.6 | The website of the game matches the theme of the game and uses in-game sprites as elements of that theme | Done | [1](https://github.com/richelbilderbeek/RubiksClock/blob/main/rubiksclock_test.cpp#L892), [2](screenshots/website.png) |
| R8.7 | Upon a new release, the devlog post is posted to LinkedIn | To do | [1](https://github.com/richelbilderbeek/RubiksClock/issues/4) |

<!-- markdownlint-enable MD013 -->
