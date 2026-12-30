// The test of each requirement of Rubik's Clock, see docs/requirements.md
#include <QtTest>

#include <algorithm>
#include <array>
#include <random>
#include <set>

#include <QDir>
#include <QFile>
#include <QImage>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QRegularExpression>

#include "qthideandshowdialog.h"
#include "qtrubiksclockmaindialog.h"
#include "qtrubiksclockmenudialog.h"
#include "qtrubiksclockwidget.h"
#include "rubiksclock.h"

using namespace ribi::ruco;

namespace {

/// Read a file in the repository, found from the current folder
QByteArray read_bytes(const QString& filename)
{
  QDir folder{QDir::current()};
  while (!folder.exists("docs/requirements.md"))
  {
    if (!folder.cdUp()) throw std::runtime_error("Run in the repository");
  }
  QFile file{folder.filePath(filename)};
  if (!file.open(QIODevice::ReadOnly))
  {
    throw std::runtime_error("Cannot read " + filename.toStdString());
  }
  return file.readAll();
}

/// Read a text file in the repository
QString read(const QString& filename) { return QString::fromUtf8(read_bytes(filename)); }

/// A row in a table of requirements
struct requirement
{
  QString id;
  QString text;
  QString status;
  QString proof;
};

QList<requirement> read_requirements()
{
  QList<requirement> requirements;
  const QRegularExpression row(R"(^\| (R\d\S*) \| (.*) \| ([^|]*) \| ([^|]*) \|$)");
  for (const QString& line: read("docs/requirements.md").split('\n'))
  {
    const auto match = row.match(line);
    if (match.hasMatch())
    {
      requirements.push_back(
        {match.captured(1), match.captured(2), match.captured(3), match.captured(4)}
      );
    }
  }
  return requirements;
}

/// All first captures of a regular expression in a text
QStringList find_all(const QString& text, const QString& pattern)
{
  QStringList found;
  const QRegularExpression regex(pattern, QRegularExpression::MultilineOption);
  for (const auto& match: regex.globalMatch(text)) found << match.captured(1);
  return found;
}

/// The section headings, without '## '
QStringList read_headings()
{
  return find_all(read("docs/requirements.md"), "^## (.*)$");
}

/// The requirements that cannot be tested by code, for example because these are
/// a matter of taste. These have another kind of proof, such as a closed GitHub issue
const std::set<QString> untestable_requirements{"R2.4"};

/// Where a requirement is tested, as 'filename#Lline'
std::multimap<QString, QString> find_requirement_tests()
{
  std::multimap<QString, QString> tests;
  const QRegularExpression documentation(R"(^ */// Tests (R[\d.]*\d): )");
  const QStringList lines{read("rubiksclock_test.cpp").split('\n')};
  for (int i = 0; i != lines.size(); ++i)
  {
    const auto match = documentation.match(lines[i]);
    if (match.hasMatch())
    {
      tests.insert({match.captured(1), "rubiksclock_test.cpp#L" + QString::number(i + 1)});
    }
  }
  return tests;
}

/// The times of the dials of one side
using Times = std::array<std::array<int, 3>, 3>;

const std::array<Side, 4> all_sides{Side::topLeft, Side::topRight, Side::bottomLeft, Side::bottomRight};

Times get_times(const Clock& clock, const bool is_front)
{
  Times times{};
  for (int x = 0; x != 3; ++x)
  {
    for (int y = 0; y != 3; ++y) times[x][y] = clock.GetTime(is_front, x, y);
  }
  return times;
}

/// A solved clock with one of the 16 ways in which pegs can be pushed in
Clock create_clock(const int pegs)
{
  Clock clock;
  for (int i = 0; i != 4; ++i) if ((pegs >> i) & 1) clock.TogglePeg(all_sides[i]);
  return clock;
}

/// The size of the widget in the tests. The clock has a margin of 30 pixels,
/// so the 3x3 grid of dials has squares of 80 pixels
const int widget_size{300};

QPoint get_dial(const int x, const int y) { return QPoint(70 + (x * 80), 70 + (y * 80)); }
QPoint get_peg(const int x, const int y) { return QPoint(110 + (x * 80), 110 + (y * 80)); }

void click(QtRubiksClockWidget& widget, const QPoint& place, const Qt::MouseButton button = Qt::LeftButton, const Qt::KeyboardModifiers modifiers = {})
{
  QTest::mouseClick(&widget, button, modifiers, place);
}

QPushButton * get_button(const QWidget& widget, const QString& text)
{
  for (QPushButton * const button: widget.findChildren<QPushButton *>())
  {
    if (button->text() == text) return button;
  }
  qFatal("No button '%s'", qPrintable(text));
}

/// The game that is started by the menu
QtRubiksClockMainDialog * start(QtRubiksClockMenuDialog& menu)
{
  menu.show();
  get_button(menu, "Start")->click();
  return menu.findChild<QtRubiksClockMainDialog *>();
}

QString get_status(const QtRubiksClockMainDialog& game)
{
  return game.findChild<QLabel *>("label_status")->text();
}

} // namespace

class rubiksclock_test : public QObject
{
  Q_OBJECT

private slots:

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

  void turning_a_wheel_twelve_steps_does_nothing()
  {
    Clock c;
    c.TogglePeg(Side::bottomRight);
    c.TurnWheel(Side::bottomRight, 12);
    QVERIFY(c.IsSolved());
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

  /// Tests R1.1: All requirements are kept in `docs/requirements.md`, in a table for each section
  void requirements_are_in_a_table_per_section()
  {
    QVERIFY(!read_requirements().isEmpty());
    const QStringList tables{find_all(read("docs/requirements.md"), R"(^(\| ID \|.*)$)")};
    QCOMPARE(tables.size(), read_headings().size());
  }

  /// Tests R1.1.1: A table of requirements has the columns 'ID' (such as `R1.1`), 'Requirement' (its text), 'Status' and 'Proof'
  void requirements_tables_have_the_same_columns()
  {
    for (const QString& header: find_all(read("docs/requirements.md"), R"(^(\| ID \|.*)$)"))
    {
      QCOMPARE(header, QString("| ID | Requirement | Status | Proof |"));
    }
  }

  /// Tests R1.1.2: The status of a requirement is 'Done' or 'To do'
  void requirements_have_a_valid_status()
  {
    for (const requirement& r: read_requirements())
    {
      QVERIFY2(r.status == "Done" || r.status == "To do", qPrintable(r.id));
    }
  }

  /// Tests R1.1.3: The proof is a test, a screenshot or a GitHub issue
  void requirements_have_valid_proof()
  {
    const QRegularExpression valid(
      R"(^(https://github\.com/richelbilderbeek/RubiksClock/(blob/main/rubiksclock_test\.cpp#L\d+|issues/\d+)|(screenshots/)?\w+\.png)$)"
    );
    for (const requirement& r: read_requirements())
    {
      const QStringList links{find_all(r.proof, R"(\[\d+\]\(([^)]*)\))")};
      QVERIFY2(!links.isEmpty(), qPrintable(r.id));
      for (const QString& link: links) QVERIFY2(valid.match(link).hasMatch(), qPrintable(r.id));
    }
  }

  /// Tests R1.1.4: The pieces of proof are numbered, e.g. '1, 2, 3'
  void requirements_proof_is_numbered()
  {
    for (const requirement& r: read_requirements())
    {
      const QStringList numbers{find_all(r.proof, R"(\[([^\]]*)\])")};
      for (int i = 0; i != numbers.size(); ++i)
      {
        QVERIFY2(numbers[i] == QString::number(i + 1), qPrintable(r.id));
      }
    }
  }

  /// Tests R1.1.5: The proof for a requirement with the 'To do' status always links to a GitHub issue
  void requirements_to_do_have_an_issue()
  {
    for (const requirement& r: read_requirements())
    {
      QVERIFY2(r.status == "Done" || r.proof.contains("/issues/"), qPrintable(r.id));
    }
  }

  /// Tests R1.2: Each requirement has a number, `Ra.b` or `Ra.b.c`
  void requirements_have_a_number()
  {
    const QRegularExpression number(R"(^R\d+\.\d+(\.\d+)?$)");
    for (const requirement& r: read_requirements())
    {
      QVERIFY2(number.match(r.id).hasMatch(), qPrintable(r.id));
    }
  }

  /// Tests R1.2.1: Each requirement that is done, and can be tested by code, is tested by one test
  void requirements_are_tested_by_one_test()
  {
    const auto tests = find_requirement_tests();
    std::set<QString> ids;
    for (const requirement& r: read_requirements())
    {
      ids.insert(r.id);
      if (r.status != "Done") continue;
      const std::size_t n_tests{untestable_requirements.count(r.id) ? 0u : 1u};
      QVERIFY2(tests.count(r.id) == n_tests, qPrintable(r.id));
    }
    for (const auto& test: tests) QVERIFY2(ids.count(test.first) == 1, qPrintable(test.first));
  }

  /// Tests R1.3: The sections, requirements and their parts are numbered successively
  void requirements_are_numbered_successively()
  {
    int section{0};
    int place{0};
    int part{0};
    for (const QString& line: read("docs/requirements.md").split('\n'))
    {
      if (line.startsWith("## "))
      {
        ++section;
        place = 0;
        QVERIFY2(line.startsWith(QString("## %1. ").arg(section)), qPrintable(line));
      }
      const QStringList ids{find_all(line, R"(^\| (R\d\S*) \|)")};
      if (ids.isEmpty()) continue;
      const bool is_part{ids[0].count('.') == 2};
      part = is_part ? part + 1 : 0;
      if (!is_part) ++place;
      QString expected{QString("R%1.%2").arg(section).arg(place)};
      if (is_part) expected += QString(".%1").arg(part);
      QCOMPARE(ids[0], expected);
    }
  }

  /// Tests R1.4: When a requirement mentions another section, it links to that section
  void requirements_link_to_other_sections()
  {
    QStringList anchors;
    for (const QString& heading: read_headings())
    {
      anchors << heading.toLower().remove(QRegularExpression("[^a-z0-9 ]")).replace(' ', '-');
    }
    // The names of sections, with the number of that section
    const std::map<QString, QString> names{{"the screen", "R4."}, {"the website", "R8."}};
    for (const requirement& r: read_requirements())
    {
      for (const QString& anchor: find_all(r.text, R"(\]\(#([^)]*)\))"))
      {
        QVERIFY2(anchors.contains(anchor), qPrintable(r.id + ": " + anchor));
      }
      QString without_links{r.text.toLower()};
      without_links.remove(QRegularExpression(R"(\[[^\]]*\]\(#[^)]*\))"));
      for (const auto& name: names)
      {
        if (r.id.startsWith(name.second)) continue;
        QVERIFY2(!without_links.contains(name.first), qPrintable(r.id + ": " + name.first));
      }
    }
  }

  /// Tests R2.1: Rubik's Clock is a simulation of the Rubik's Clock puzzle
  void game_simulates_the_puzzle()
  {
    QVERIFY(read("docs/README.md").contains("Rubik's Clock is a simulation of the Rubik's Clock puzzle"));
  }

  /// Tests R2.2: The goal is to make all eighteen dials point up, to 12 o'clock
  void goal_is_to_make_all_dials_point_up()
  {
    QVERIFY(read("docs/README.md").contains("The goal is to make all eighteen dials point up, to 12 o'clock"));
    // The other way around: undo the moves
    Clock clock;
    clock.TogglePeg(Side::topRight);
    clock.TurnWheel(Side::topLeft, 3);
    clock.TurnWheel(Side::topRight, 5);
    QVERIFY(!clock.IsSolved());
    clock.TurnWheel(Side::topLeft, 9);
    QVERIFY(!clock.IsSolved());
    clock.TurnWheel(Side::topRight, 7);
    QVERIFY(clock.IsSolved());
  }

  /// Tests R2.3: The game is played by clicking with the mouse
  void game_is_played_with_the_mouse()
  {
    QtRubiksClockMainDialog game;
    const auto widget = game.findChild<QtRubiksClockWidget *>();
    const Times before{get_times(widget->GetClock(), true)};
    QTest::keyClick(&game, Qt::Key_Up);
    QCOMPARE(get_times(widget->GetClock(), true), before);
    game.show();
    QTest::mouseClick(widget, Qt::LeftButton, {}, QPoint(widget->width() / 2 - 101, widget->height() / 2 - 101));
    QVERIFY(get_times(widget->GetClock(), true) != before);
  }

  /// Tests R3.1: The clock has two sides, with nine dials each. There are four pegs and four wheels
  void clock_has_two_sides()
  {
    const Clock solved;
    for (const bool is_front: { true, false })
    {
      for (const auto& column: get_times(solved, is_front)) for (const int time: column) QCOMPARE(time, 0);
      for (const Side side: all_sides) QCOMPARE(solved.IsPegPressed(is_front, GetX(side), GetY(side)), !is_front);
    }
    // Each corner has another wheel
    std::set<Times> times;
    for (const Side side: all_sides)
    {
      Clock clock;
      clock.TogglePeg(side);
      clock.TurnWheel(side, 1);
      times.insert(get_times(clock, true));
    }
    QCOMPARE(times.size(), all_sides.size());
  }

  /// Tests R3.2: A peg that is pushed in at one side, sticks out at the other side
  void pegs_go_through_the_clock()
  {
    for (int pegs = 0; pegs != 16; ++pegs)
    {
      const Clock clock{create_clock(pegs)};
      for (const Side side: all_sides)
      {
        // The back is mirrored
        QCOMPARE(clock.IsPegPressed(true, GetX(side), GetY(side)), !clock.IsPegPressed(false, 1 - GetX(side), GetY(side)));
      }
    }
  }

  /// Tests R3.3: Turning a wheel turns its corner dial by one hour. At the other side, it turns in the other direction
  void wheel_turns_its_corner()
  {
    for (int pegs = 0; pegs != 16; ++pegs)
    {
      for (const Side side: all_sides)
      {
        Clock clock{create_clock(pegs)};
        const int x{GetX(side) * 2};
        const int y{GetY(side) * 2};
        clock.TurnWheel(side, 1);
        QCOMPARE(clock.GetTime(true, x, y), 1);
        QCOMPARE(clock.GetTime(false, 2 - x, y), 11);
        clock.TurnWheel(side, -1);
        QVERIFY(clock.IsSolved());
      }
    }
  }

  /// Tests R3.4: A wheel with a peg that sticks out also turns the dials around that peg and every other peg that sticks out
  void pegs_connect_dials()
  {
    for (int pegs = 0; pegs != 16; ++pegs)
    {
      for (const Side side: all_sides)
      {
        Clock clock{create_clock(pegs)};
        // The peg of the wheel sticks out at one of the sides
        const bool is_front{!clock.IsPegPressed(true, GetX(side), GetY(side))};
        Times expected{};
        Times other{};
        for (int x = 0; x != 2; ++x)
        {
          for (int y = 0; y != 2; ++y)
          {
            if (clock.IsPegPressed(is_front, x, y)) continue;
            for (const int dx: { 0, 1 }) for (const int dy: { 0, 1 }) expected[x + dx][y + dy] = is_front ? 1 : 11;
            // At the other side, only the corners turn
            other[2 - (x * 2)][y * 2] = is_front ? 11 : 1;
          }
        }
        clock.TurnWheel(side, 1);
        QCOMPARE(get_times(clock, is_front), expected);
        QCOMPARE(get_times(clock, !is_front), other);
      }
    }
  }

  /// Tests R3.5: A new game starts with a scrambled clock
  void new_game_is_scrambled()
  {
    std::set<Times> times;
    for (int i = 0; i != 5; ++i)
    {
      const QtRubiksClockMainDialog game;
      const Clock& clock{game.findChild<QtRubiksClockWidget *>()->GetClock()};
      QVERIFY(!clock.IsSolved());
      times.insert(get_times(clock, true));
    }
    QCOMPARE(static_cast<int>(times.size()), 5);
  }

  /// Tests R3.6: The clock is solved when all dials at both sides point up
  void clock_is_solved_when_all_dials_point_up()
  {
    // The pegs do not matter
    for (int pegs = 0; pegs != 16; ++pegs) QVERIFY(create_clock(pegs).IsSolved());
    // Turning the middle of one side only: the other side still points up
    for (const bool is_front: { true, false })
    {
      Clock clock{create_clock(is_front ? 0 : 15)};
      clock.TurnWheel(Side::topLeft, 1);
      for (const Side side: all_sides) clock.TogglePeg(side);
      clock.TurnWheel(Side::topLeft, -1);
      QCOMPARE(clock.GetTime(is_front, 0, 0), 0);
      QVERIFY(clock.GetTime(is_front, 1, 1) != 0);
      QVERIFY(!clock.IsSolved());
    }
  }

  /// Tests R4.1: The game starts with a menu that has the buttons 'Start', 'About' and 'Quit'
  void game_starts_with_a_menu()
  {
    QtRubiksClockMenuDialog menu;
    menu.show();
    for (const QString text: { "Start", "About", "Quit" }) QVERIFY(get_button(menu, text)->isVisible());
    QtRubiksClockMainDialog * const game{start(menu)};
    QVERIFY(game->isVisible());
    QVERIFY(!menu.isVisible());
    game->close();
    get_button(menu, "Quit")->click();
    QVERIFY(!menu.isVisible());
    QVERIFY(read("qtmain.cpp").contains("QtRubiksClockMenuDialog d;"));
  }

  /// Tests R4.2: Clicking on a corner dial turns it clockwise, right-clicking or Shift-clicking counter-clockwise. Clicking on a peg pushes or pulls it
  void clicking_turns_and_pushes()
  {
    QtRubiksClockWidget widget;
    widget.resize(widget_size, widget_size);
    QSignalSpy spy(&widget, &QtRubiksClockWidget::clock_changed);
    for (const bool is_front: { true, false })
    {
      QCOMPARE(widget.GetDisplayFront(), is_front);
      for (const Side side: all_sides)
      {
        const int x{GetX(side)};
        const int y{GetY(side)};
        const auto get_time = [&]() { return widget.GetClock().GetTime(is_front, x * 2, y * 2); };
        click(widget, get_dial(x * 2, y * 2));
        QCOMPARE(get_time(), 1);
        click(widget, get_dial(x * 2, y * 2), Qt::RightButton);
        QCOMPARE(get_time(), 0);
        click(widget, get_dial(x * 2, y * 2), Qt::LeftButton, Qt::ShiftModifier);
        QCOMPARE(get_time(), 11);
        click(widget, get_dial(x * 2, y * 2));
        QVERIFY(widget.GetClock().IsSolved());
        const bool is_pressed{widget.GetClock().IsPegPressed(is_front, x, y)};
        click(widget, get_peg(x, y));
        QCOMPARE(widget.GetClock().IsPegPressed(is_front, x, y), !is_pressed);
        click(widget, get_peg(x, y));
        QCOMPARE(widget.GetClock().IsPegPressed(is_front, x, y), is_pressed);
      }
      widget.Flip();
    }
    // Clicking somewhere else does nothing
    const auto n_changes = spy.count();
    QCOMPARE(n_changes, 2 * 4 * 6);
    click(widget, get_dial(1, 1));
    click(widget, QPoint(1, 1));
    QCOMPARE(spy.count(), n_changes);
  }

  /// Tests R4.3: Each dial has a black hand and a red mark at 12 o'clock. A peg that sticks out is yellow, a peg that is pushed in is small and dark
  void dials_and_pegs_can_be_seen()
  {
    QtRubiksClockWidget widget;
    widget.resize(widget_size * 2, widget_size * 2);
    for (const bool is_pressed: { false, true })
    {
      const QImage image{widget.grab().toImage()};
      const int hour{is_pressed ? 1 : 0};
      QCOMPARE(widget.GetClock().GetTime(true, 0, 0), hour);
      for (int x = 0; x != 3; ++x)
      {
        for (int y = 0; y != 3; ++y)
        {
          const QPoint middle{get_dial(x, y) * 2};
          QCOMPARE(image.pixelColor(middle + QPoint(0, -40)) == QColor(Qt::black), widget.GetClock().GetTime(true, x, y) == 0);
          QCOMPARE(image.pixelColor(middle + QPoint(20, -35)) == QColor(Qt::black), widget.GetClock().GetTime(true, x, y) == 1);
          const QColor mark{image.pixelColor(middle - QPoint(0, 53))};
          QVERIFY(mark.red() > mark.blue() + 50);
        }
      }
      const QPoint peg{get_peg(0, 0) * 2};
      QCOMPARE(image.pixelColor(peg), is_pressed ? QColor(128, 128, 0) : QColor(255, 255, 0));
      QCOMPARE(image.pixelColor(peg + QPoint(18, 0)) == QColor(255, 255, 0), !is_pressed);
      click(widget, peg);
      click(widget, get_dial(0, 0) * 2);
    }
  }

  /// Tests R4.4: Clicking 'Flip' shows the other side of the clock, which has a darker color
  void flip_shows_the_other_side()
  {
    QtRubiksClockMainDialog game;
    game.show();
    const auto widget = game.findChild<QtRubiksClockWidget *>();
    const auto get_lightness = [&]() { return widget->grab().toImage().pixelColor(widget->rect().center() + QPoint(0, widget->width() / 8)).red(); };
    const int front{get_lightness()};
    get_button(game, "Flip")->click();
    QVERIFY(!widget->GetDisplayFront());
    QVERIFY(get_lightness() < front);
    get_button(game, "Flip")->click();
    QVERIFY(widget->GetDisplayFront());
    QCOMPARE(get_lightness(), front);
  }

  /// Tests R4.5: Clicking 'Scramble' scrambles the clock
  void scramble_scrambles_the_clock()
  {
    QtRubiksClockMainDialog game;
    const auto widget = game.findChild<QtRubiksClockWidget *>();
    widget->SetClock(Clock());
    QVERIFY(widget->GetClock().IsSolved());
    get_button(game, "Scramble")->click();
    QVERIFY(!widget->GetClock().IsSolved());
  }

  /// Tests R4.6: The text above the clock shows which side is shown and if the clock is solved
  void text_shows_side_and_solved()
  {
    QtRubiksClockMainDialog game;
    QCOMPARE(get_status(game), QString("Front: make all dials point up"));
    get_button(game, "Flip")->click();
    QCOMPARE(get_status(game), QString("Back: make all dials point up"));
    game.findChild<QtRubiksClockWidget *>()->SetClock(Clock());
    QCOMPARE(get_status(game), QString("Back: solved!"));
    get_button(game, "Flip")->click();
    QCOMPARE(get_status(game), QString("Front: solved!"));
  }

  /// Tests R4.7: The clock scales to the size of the window
  void clock_scales()
  {
    QtRubiksClockWidget widget;
    for (const int scale: { 1, 2, 3 })
    {
      // In the middle of a window that is too wide
      widget.resize((widget_size * scale) + 100, widget_size * scale);
      widget.SetClock(Clock());
      click(widget, (get_dial(0, 0) * scale) + QPoint(50, 0));
      QCOMPARE(widget.GetClock().GetTime(true, 0, 0), 1);
    }
  }

  /// Tests R4.8: Pressing Escape goes back to the menu
  void escape_goes_back_to_the_menu()
  {
    QtRubiksClockMenuDialog menu;
    QtRubiksClockMainDialog * const game{start(menu)};
    QTest::keyClick(game, Qt::Key_Space);
    QVERIFY(game->isVisible());
    QTest::keyClick(game, Qt::Key_Escape);
    QVERIFY(menu.isVisible());
  }

  /// Tests R4.9: 'About' shows the version of the game, its history and its license
  void about_shows_the_version()
  {
    QtRubiksClockMenuDialog menu;
    menu.show();
    get_button(menu, "About")->click();
    const auto about = menu.findChild<QMessageBox *>();
    QVERIFY(about);
    const QString version{QString::fromStdString(GetVersion())};
    QVERIFY(about->text().contains("version " + version));
    QVERIFY(about->text().contains("GPL-3.0"));
    QVERIFY(about->detailedText().contains("Version 1.0"));
    QVERIFY(about->detailedText().contains("Version " + version));
  }

  /// Tests R5.1: The code is at <https://github.com/richelbilderbeek/RubiksClock>
  void code_is_on_github()
  {
    QVERIFY(read("zensical.toml").contains("repo_url = \"https://github.com/richelbilderbeek/RubiksClock\""));
  }

  /// Tests R5.2: Written in C++17
  void code_is_cpp17()
  {
    QCOMPARE(__cplusplus / 100, 2017L);
  }

  /// Tests R5.3: The game uses Qt 6
  void game_uses_qt6()
  {
    QCOMPARE(QT_VERSION_MAJOR, 6);
    QVERIFY(read("RubiksClock.pro").contains("lessThan(QT_MAJOR_VERSION, 6): error"));
  }

  /// Tests R5.4: The game is free software, with the GPL 3.0 license
  void license_is_gpl3()
  {
    QVERIFY(read("LICENSE").contains("GNU GENERAL PUBLIC LICENSE"));
    QVERIFY(read("LICENSE").contains("Version 3"));
  }

  /// Tests R5.5: Rubik's Clock has a 100% code coverage
  void code_coverage_is_complete()
  {
    // No line of the code is excluded from being measured
    QDir folder{QDir::current()};
    while (!folder.exists("docs/requirements.md")) QVERIFY(folder.cdUp());
    for (const QString& filename: folder.entryList({"*.cpp", "*.h"}))
    {
      if (filename.endsWith("_test.cpp")) continue;
      QVERIFY2(!read(filename).contains("_EXCL_"), qPrintable(filename));
      QVERIFY2(!read(".github/workflows/check_build.yaml").contains(filename), qPrintable(filename));
    }
    const QString script{read(".github/workflows/check_build.yaml")};
    for (const QString text: { "--fail-under-line 100", "--fail-under-branch 100", "start_and_close_game.sh" })
    {
      QVERIFY2(script.contains(text), qPrintable(text));
    }
  }

  /// Tests R5.6: The proof of a requirement that is tested by code is a direct link to its test
  void requirements_link_to_their_test()
  {
    const auto tests = find_requirement_tests();
    for (const requirement& r: read_requirements())
    {
      if (r.status != "Done" || untestable_requirements.count(r.id)) continue;
      const auto test = tests.find(r.id);
      QVERIFY2(test != tests.end(), qPrintable(r.id));
      // If this fails, run 'scripts/update_requirements_proof.py'
      QVERIFY2(r.proof.contains("/blob/main/" + test->second + ")"), qPrintable(r.id));
    }
  }

  /// Tests R6.1: The game is cross-platform: it runs on Linux and Windows
  void game_runs_on_linux_and_windows()
  {
    QVERIFY(read(".github/workflows/build_game.yaml").contains("build_desktop:"));
    QVERIFY(read(".github/workflows/build_game.yaml").contains("build_windows:"));
  }

  /// Tests R6.2: The Windows version can be downloaded and runs without installing Qt
  void windows_version_is_self_contained()
  {
    QVERIFY(read("docs/README.md").contains("rubiksclock_windows.zip"));
    QVERIFY(read(".github/workflows/build_game.yaml").contains("keep running without Qt being installed"));
  }

  /// Tests R6.3: The game can be played in a web browser
  void game_can_be_played_in_a_browser()
  {
    QVERIFY(read(".github/workflows/build_game.yaml").contains("build_wasm:"));
    QVERIFY(read("docs/play.md").contains("<iframe src=\"game/rubiksclock.html\""));
  }

  /// Tests R6.4: The game can be played on itch.io
  void game_is_on_itch()
  {
    QVERIFY(read("docs/README.md").contains("https://richelbilderbeek.itch.io/rubiks-clock"));
  }

  /// Tests R6.5: Every change to the game is uploaded to itch.io automatically
  void game_is_uploaded_to_itch()
  {
    QVERIFY(read(".github/workflows/release_itch.yaml").contains("workflow_run:"));
    QVERIFY(read(".github/workflows/release_itch.yaml").contains("butler push"));
  }

  /// Tests R6.6: The game can be downloaded as a Debian package
  void game_is_a_debian_package()
  {
    QVERIFY(read("docs/README.md").contains("https://richelbilderbeek.github.io/RubiksClock/rubiksclock.deb"));
    QVERIFY(read("debian/control").contains("Package: rubiks-clock"));
    QVERIFY(read(".github/workflows/create_zensical_website.yaml").contains("name: rubiksclock_debian"));
  }

  /// Tests R7.1: A CI script checks that the game builds and that its tests pass
  void ci_builds_and_tests()
  {
    QVERIFY(read(".github/workflows/check_build.yaml").contains("qmake6 RubiksClock.pro"));
    QVERIFY(read(".github/workflows/check_build.yaml").contains("./rubiksclock_test"));
  }

  /// Tests R7.2: A CI script checks that the code coverage is 100%
  void ci_checks_coverage()
  {
    QVERIFY(read(".github/workflows/check_build.yaml").contains("Measure code coverage, fail if below 100%"));
  }

  /// Tests R7.3: A CI script checks that the desktop versions start and keep running
  void ci_starts_the_desktop_versions()
  {
    QCOMPARE(read(".github/workflows/build_game.yaml").count("The game must start and keep running"), 2);
  }

  /// Tests R7.4: A CI script checks that the browser version works, by playing it in a browser
  void ci_plays_the_browser_version()
  {
    QVERIFY(read(".github/workflows/build_game.yaml").contains("python scripts/test_play_page.py"));
  }

  /// Tests R7.5: A CI script checks the style of all Markdown files
  void ci_checks_markdown()
  {
    QVERIFY(read(".github/workflows/check_markdown.yaml").contains("markdownlint"));
  }

  /// Tests R7.6: A CI script checks the spelling of all Markdown files
  void ci_checks_spelling()
  {
    QVERIFY(read(".github/workflows/check_spelling.yaml").contains("pyspelling"));
  }

  /// Tests R7.7: A CI script checks for broken links
  void ci_checks_links()
  {
    QVERIFY(read(".github/workflows/check_links.yaml").contains("link-check"));
  }

  /// Tests R7.8: A CI script checks that the Debian package installs, runs and uninstalls
  void ci_checks_the_debian_package()
  {
    const QString script{read(".github/workflows/build_game.yaml")};
    for (const QString text: { "\"debian:13\"", "\"ubuntu:24.04\"", "The package must install",
      "The installed game must run on a screen", "The package must uninstall" })
    {
      QVERIFY2(script.contains(text), qPrintable(text));
    }
  }

  /// Tests R7.9: The game's code coverage is displayed as a badge in the root `README.md` file
  void readme_shows_code_coverage_badge()
  {
    const QString readme{read("README.md")};
    QVERIFY(readme.contains("codecov.io/gh/richelbilderbeek/"));
    QVERIFY(readme.contains("badge.svg"));
  }

  /// Tests R8.1: There is a Zensical website about the game, that is updated by a CI script
  void website_is_updated_by_ci()
  {
    QVERIFY(read(".github/workflows/create_zensical_website.yaml").contains("zensical build"));
    QVERIFY(read(".github/workflows/create_zensical_website.yaml").contains("actions/deploy-pages"));
  }

  /// Tests R8.2: The 'Play' page has the game, playable in the browser
  void play_page_has_the_game()
  {
    QVERIFY(read("zensical.toml").contains("\"play.md\""));
    QVERIFY(read("docs/play.md").contains("<iframe"));
  }

  /// Tests R8.3: The 'Devlog' page has the posts of the devlog on itch.io, newest first
  void devlog_is_newest_first()
  {
    const QStringList dates{find_all(read("docs/devlog.md"), R"(^(\d{4}-\d{2}-\d{2})\. )")};
    QVERIFY(!dates.isEmpty());
    QVERIFY(std::is_sorted(dates.rbegin(), dates.rend()));
  }

  /// Tests R8.4: The visitors of each page are counted with GoatCounter, without using cookies
  void visitors_are_counted()
  {
    QVERIFY(read("zensical.toml").contains("javascripts/goatcounter.js"));
    QVERIFY(read("docs/javascripts/goatcounter.js").contains("goatcounter.com"));
  }

  /// Tests R8.5: The 'Screenshots' page shows screenshots of new features in later releases
  void screenshots_page_shows_new_features()
  {
    QVERIFY(read("zensical.toml").contains("{ \"Screenshots\" = \"screenshots.md\" }"));
    const QString page{read("docs/screenshots.md")};
    const QStringList versions{find_all(page, R"(^## (Next version|Version \d+\.\d+)$)")};
    QVERIFY(versions.size() > 1);
    // Each version says what is new and shows it
    for (const QString& section: page.split("\n## ").mid(1))
    {
      QVERIFY2(section.contains("\nNew: "), qPrintable(section));
      const QStringList pictures{find_all(section, R"(!\[[^\]]+\]\(([^)]+)\))")};
      QVERIFY2(!pictures.isEmpty(), qPrintable(section));
      for (const QString& picture: pictures) QVERIFY(!read_bytes("docs/" + picture).isEmpty());
    }
  }

  /// Tests R8.6: The website matches the theme of the game and uses in-game sprites
  void website_uses_in_game_sprites()
  {
    QVERIFY(read("zensical.toml").contains("\"stylesheets/rubiksclock.css\""));
    const QString style{read("docs/stylesheets/rubiksclock.css")};
    // The picture of the menu
    QVERIFY(style.contains("../clock.png"));
    QCOMPARE(read_bytes("docs/clock.png"), read_bytes("GameRubiksClockTransparent.png"));
    QVERIFY(read("qtrubiksclockmenudialog.ui").contains(":/images/GameRubiksClockTransparent.png"));
    // The gradient of the game
    QVERIFY(read("qtrubiksclockmaindialog.ui").contains("stop: 0  #8080ff, stop: 1 #ffffff"));
    QVERIFY(style.contains("linear-gradient(to bottom right, #8080ff, #ffffff)"));
  }
};

QTEST_MAIN(rubiksclock_test)
#include "rubiksclock_test.moc"
