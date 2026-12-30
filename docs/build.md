# Build

Rubik's Clock is programmed in C++17 and [Qt 6](https://www.qt.io).

On Debian or Ubuntu:

```bash
sudo apt install build-essential qt6-base-dev
qmake6 RubiksClock.pro
make
./rubiksclock
```

To build and run the tests:

```bash
qmake6 rubiksclock_test.pro
make
./rubiksclock_test
```

To build the Debian package:

```bash
sudo apt install build-essential debhelper qt6-base-dev
dpkg-buildpackage --build=binary --no-sign
```

To work on the game in Qt Creator, open `RubiksClock.pro`.

See the workflow `.github/workflows/build_game.yaml`
for how the browser and Windows versions are built.
