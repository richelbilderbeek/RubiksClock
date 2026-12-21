// Tests for Rubik's Clock
// Run with: ./rubiksclock_test
#include <QtTest>

#include <random>

#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QSignalSpy>

#include "qthideandshowdialog.h"
#include "qtrubiksclockmaindialog.h"
#include "qtrubiksclockwidget.h"
#include "qtrubiksclockmenudialog.h"
#include "rubiksclock.h"

using namespace ribi::ruco;

class rubiksclock_test : public QObject
{
  Q_OBJECT

private slots:

  void new_clock_is_solved()
  {
    const Clock c;
    QVERIFY(c.IsSolved());
    for (int x = 0; x != 3; ++x)
    {
      for (int y = 0; y != 3; ++y)
      {
        QCOMPARE(c.GetTime(true, x, y), 0);
        QCOMPARE(c.GetTime(false, x, y), 0);
      }
    }
  }

  void sides_convert_to_coordinates_and_back()
  {
    for (const auto side: { Side::topLeft, Side::topRight, Side::bottomLeft, Side::bottomRight })
    {
      QCOMPARE(ToSide(GetX(side), GetY(side)), side);
    }
  }

  void toggling_a_peg_twice_gives_the_original()
  {
    Clock c;
    const bool before{c.IsPegPressed(true, 0, 0)};
    c.TogglePeg(Side::topLeft);
    QCOMPARE(c.IsPegPressed(true, 0, 0), !before);
    c.TogglePeg(Side::topLeft);
    QCOMPARE(c.IsPegPressed(true, 0, 0), before);
  }

  void a_pressed_peg_is_up_at_the_back()
  {
    Clock c;
    c.TogglePeg(Side::topLeft);
    QCOMPARE(c.IsPegPressed(false, 1, 0), !c.IsPegPressed(true, 0, 0));
  }

  void turning_a_wheel_unsolves_and_turning_back_solves()
  {
    for (const auto side: { Side::topLeft, Side::topRight, Side::bottomLeft, Side::bottomRight })
    {
      Clock c;
      c.TurnWheel(side, 1);
      QVERIFY(!c.IsSolved());
      c.TurnWheel(side, -1);
      QVERIFY(c.IsSolved());
    }
  }

  void turning_a_wheel_twelve_steps_does_nothing()
  {
    Clock c;
    c.TogglePeg(Side::bottomRight);
    c.TurnWheel(Side::bottomRight, 12);
    QVERIFY(c.IsSolved());
  }

  void scramble_unsolves()
  {
    std::mt19937 rng(42);
    Clock c;
    c.Scramble(rng);
    QVERIFY(!c.IsSolved());
  }

  void version_is_known()
  {
    QVERIFY(!GetVersion().empty());
    QVERIFY(!GetVersionHistory().empty());
  }

  void menu_dialog_can_be_shown()
  {
    QtRubiksClockMenuDialog d;
    d.show();
    QVERIFY(QTest::qWaitForWindowExposed(&d));
  }

  void main_dialog_responds_to_clicks()
  {
    QtRubiksClockMainDialog d;
    d.show();
    QVERIFY(QTest::qWaitForWindowExposed(&d));
    const int n{10};
    for (int x = 0; x != n; ++x)
    {
      for (int y = 0; y != n; ++y)
      {
        const QPoint p(
          (x * d.width()) / n + d.width() / (2 * n),
          (y * d.height()) / n + d.height() / (2 * n)
        );
        QTest::mouseClick(&d, Qt::LeftButton, Qt::NoModifier, p);
        QTest::mouseClick(&d, Qt::RightButton, Qt::NoModifier, p);
      }
    }
    QVERIFY(d.isVisible());
  }

  void clicking_dials_turns_them_and_clicking_pegs_toggles_them()
  {
    QtRubiksClockWidget w;
    w.resize(300, 300);
    w.show();
    QVERIFY(QTest::qWaitForWindowExposed(&w));
    QSignalSpy spy(&w, &QtRubiksClockWidget::clock_changed);
    // The clock is 300 pixels wide, with a margin of 30 pixels,
    // so the 3x3 grid of dials has cells of 80 pixels
    const auto dial = [](const int x, const int y) { return QPoint(30 + 40 + (x * 80), 30 + 40 + (y * 80)); };
    const auto peg = [](const int x, const int y) { return QPoint(30 + 80 + (x * 80), 30 + 80 + (y * 80)); };
    for (const bool front: { true, false })
    {
      QCOMPARE(w.GetDisplayFront(), front);
      for (int x = 0; x != 2; ++x)
      {
        for (int y = 0; y != 2; ++y)
        {
          QTest::mouseClick(&w, Qt::LeftButton, Qt::NoModifier, dial(x * 2, y * 2));
          QVERIFY(!w.GetClock().IsSolved());
          QTest::mouseClick(&w, Qt::RightButton, Qt::NoModifier, dial(x * 2, y * 2));
          QVERIFY(w.GetClock().IsSolved());
          QTest::mouseClick(&w, Qt::LeftButton, Qt::ShiftModifier, dial(x * 2, y * 2));
          QVERIFY(!w.GetClock().IsSolved());
          QTest::mouseClick(&w, Qt::LeftButton, Qt::NoModifier, dial(x * 2, y * 2));
          QVERIFY(w.GetClock().IsSolved());
          QTest::mouseClick(&w, Qt::LeftButton, Qt::NoModifier, peg(x, y));
          QTest::mouseClick(&w, Qt::LeftButton, Qt::NoModifier, peg(x, y));
        }
      }
      // Clicking next to the clock does nothing
      const int n_changes{static_cast<int>(spy.count())};
      QTest::mouseClick(&w, Qt::LeftButton, Qt::NoModifier, QPoint(1, 1));
      QCOMPARE(static_cast<int>(spy.count()), n_changes);
      w.Flip();
    }
    QCOMPARE(static_cast<int>(spy.count()), 2 * 4 * 6);
  }

  void main_dialog_shows_if_the_clock_is_solved()
  {
    QtRubiksClockMainDialog d;
    d.show();
    QVERIFY(QTest::qWaitForWindowExposed(&d));
    QLabel * const status{d.findChild<QLabel*>("label_status")};
    QVERIFY(status);
    // A new game starts scrambled
    QCOMPARE(status->text(), QString("Front: make all dials point up"));
    d.findChild<QtRubiksClockWidget*>("clock")->SetClock(Clock());
    QCOMPARE(status->text(), QString("Front: solved!"));
    d.findChild<QPushButton*>("button_flip")->click();
    QCOMPARE(status->text(), QString("Back: solved!"));
    d.findChild<QPushButton*>("button_flip")->click();
    QCOMPARE(status->text(), QString("Front: solved!"));
    d.findChild<QPushButton*>("button_scramble")->click();
    QCOMPARE(status->text(), QString("Front: make all dials point up"));
  }

  void menu_dialog_shows_about_box()
  {
    QtRubiksClockMenuDialog d;
    d.show();
    QVERIFY(QTest::qWaitForWindowExposed(&d));
    d.findChild<QPushButton*>("button_about")->click();
    QMessageBox * const box{d.findChild<QMessageBox*>()};
    QVERIFY(box);
    QVERIFY(box->text().contains("Rubik's Clock"));
    box->close();
  }

  void menu_dialog_starts_game_and_shows_again_after_game()
  {
    QtRubiksClockMenuDialog d;
    d.show();
    QVERIFY(QTest::qWaitForWindowExposed(&d));
    d.findChild<QPushButton*>("button_start")->click();
    QVERIFY(!d.isVisible());
    QtRubiksClockMainDialog * const game{d.findChild<QtRubiksClockMainDialog*>()};
    QVERIFY(game);
    QVERIFY(game->isVisible());
    QTest::keyClick(game, Qt::Key_A); // Other keys are ignored
    QVERIFY(game->isVisible());
    QTest::keyClick(game, Qt::Key_Escape);
    QVERIFY(d.isVisible());
  }

  void hide_and_show_dialog_calls_function_when_child_closes()
  {
    ribi::QtHideAndShowDialog parent;
    ribi::QtHideAndShowDialog * const child{new ribi::QtHideAndShowDialog(&parent)};
    bool is_called{false};
    parent.show();
    parent.ShowChild(child, [&is_called]() { is_called = true; });
    QVERIFY(!parent.isVisible());
    child->close();
    QVERIFY(is_called);
    QVERIFY(parent.isVisible());
  }

  void menu_dialog_quits()
  {
    QtRubiksClockMenuDialog d;
    d.show();
    QVERIFY(QTest::qWaitForWindowExposed(&d));
    d.findChild<QPushButton*>("button_quit")->click();
    QVERIFY(!d.isVisible());
  }
};

QTEST_MAIN(rubiksclock_test)
#include "rubiksclock_test.moc"
