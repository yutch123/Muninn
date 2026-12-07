#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/component/component.hpp>
#include <ftxui/dom/elements.hpp>

#include "../loader/QuestionSetLoader.h"
#include "../question/QuestionSet.h"
#include "../theme/Theme.h"

#include <string>
#include <vector>

int main()
{
    auto screen = ftxui::ScreenInteractive::Fullscreen();

    // Application state
    int selectedItem = 0;
    int currentScreen = 0;
    int selectedSet = 0;
    int currentQuestion = 0;

    std::string userAnswer;

    // Question sets
    QuestionSet questionSet;
    std::vector<QuestionSet> questionSets;

    QuestionSetLoader loader;
    std::string error;

    bool isLoaded = loader.LoadFromFile(
        "../../../data/LogicPuzzles.json",
        questionSet,
        error
    );

    if (isLoaded)
    {
        questionSets.push_back(questionSet);
    }

    // =======
    // SCREEN 1: MAIN MENU
    // =======

    auto menuScreen = ftxui::Renderer([&]()->ftxui::Element {

        auto title = ftxui::text("KNOWLEDGE TRAINER")
            | ftxui::bold
            | ftxui::color(ftxui::Color::White);

        auto subtitle = ftxui::text("LEARN | PRACTICE | IMPROVE")
            | ftxui::color(ftxui::Color::RGB(145, 145, 145))
            | ftxui::dim;

        auto header = ftxui::vbox({
            title | ftxui::center,
            subtitle | ftxui::center
        });

        auto menuItem = [](const std::string& label, bool selected)
            -> ftxui::Element {

            if (selected) {
                return ftxui::text("  > " + label + "  ")
                    | ftxui::bold
                    | ftxui::color(ftxui::Color::White)
                    | ftxui::bgcolor(ftxui::Color::RGB(110, 25, 30));
            }

            return ftxui::text("    " + label)
                | ftxui::color(ftxui::Color::RGB(180, 180, 180));
        };

        auto menu = ftxui::vbox({
            menuItem("Start learning", selectedItem == 0),
            menuItem("Question sets", selectedItem == 1),
            ftxui::filler(),
            menuItem("Statistics", selectedItem == 2),
            ftxui::filler(),
            menuItem("Settings", selectedItem == 3),
            ftxui::filler(),
            menuItem("Exit", selectedItem == 4)
            }) | ftxui::borderStyled(MuninnTheme::Border);

        return ftxui::vbox({
            header,
            ftxui::separator()
                | ftxui::color(MuninnTheme::Separator),
            menu,
            ftxui::separator()
                | ftxui::color(MuninnTheme::Separator),
            ftxui::text("Developed by Dmitry Ivanov | Suggestions: WeLink")
            }) | ftxui::borderStyled(MuninnTheme::Border);
        });

    // ==========================================
    // SCREEN 2: LEARNING MODE
    // ==========================================

    auto learningScreen = ftxui::Renderer([&]() -> ftxui::Element {

        return ftxui::vbox({
            ftxui::text("LEARNING MODE")
                | ftxui::bold
                | ftxui::color(ftxui::Color::White)
                | ftxui::center,

            ftxui::text("Choose a question set and start learning.")
                | ftxui::color(ftxui::Color::RGB(200, 200, 200))
                | ftxui::center,

            ftxui::filler(),

            ftxui::text("< Back [ESC]")
                | ftxui::color(ftxui::Color::RGB(180, 180, 180))
            }) | ftxui::borderStyled(MuninnTheme::Border);
        });


    // ==========================================
    // SCREEN 3: QUESTION SETS
    // ==========================================

    auto setsScreen = ftxui::Renderer([&]() -> ftxui::Element {

        auto title = ftxui::text("QUESTION SETS")
            | ftxui::bold
            | ftxui::color(ftxui::Color::White);

        auto subtitle = ftxui::text(
            "Browse and manage your question sets."
        )
            | ftxui::color(ftxui::Color::RGB(200, 200, 200));

        auto backText = ftxui::text("< Back [ESC]")
            | ftxui::color(ftxui::Color::RGB(180, 180, 180));

        if (!questionSets.empty())
        {
            auto questionSetInfo = ftxui::vbox({

                ftxui::text(questionSets[selectedSet].title)
                    | ftxui::bold
                    | ftxui::color(ftxui::Color::White),

                ftxui::text(questionSets[selectedSet].description)
                    | ftxui::color(ftxui::Color::RGB(180, 180, 180)),

                ftxui::text(
                    "Questions: " +
                    std::to_string(
                        questionSets[selectedSet].questions.size()
                    )
                )
                    | ftxui::color(ftxui::Color::RGB(145, 145, 145))

                }) | ftxui::borderStyled(
                    ftxui::Color::RGB(110, 25, 30)
                );

            return ftxui::vbox({
                title | ftxui::center,
                subtitle | ftxui::center,
                ftxui::filler(),
                questionSetInfo | ftxui::center,
                backText
                }) | ftxui::borderStyled(MuninnTheme::Border);
        }

        return ftxui::vbox({
            title | ftxui::center,
            subtitle | ftxui::center,
            ftxui::filler(),

            ftxui::text("Error loading question set: " + error)
                | ftxui::color(ftxui::Color::Red)
                | ftxui::center,

            backText
            }) | ftxui::borderStyled(MuninnTheme::Border);
        });


    // ==========================================
    // SCREEN 4: TEST MODE
    // ==========================================

    ftxui::InputOption answerInputOption;

    answerInputOption.multiline = true;

    answerInputOption.transform = [](ftxui::InputState state) {

        state.element |= ftxui::bgcolor(ftxui::Color::Black);
        state.element |= ftxui::color(ftxui::Color::White);

        if (state.is_placeholder)
        {
            state.element |= ftxui::color(ftxui::Color::GrayDark);
        }

        state.element |= ftxui::borderStyled(
            ftxui::Color::RGB(180, 30, 40)
        );

        return state.element;
    };

    auto answerInput = ftxui::Input(
        &userAnswer,
        "Your answer...",
        answerInputOption
    );

    auto testContainer = ftxui::Container::Vertical({
        answerInput
        });

    auto testScreen = ftxui::Renderer(
        testContainer,
        [&]() -> ftxui::Element {

            if (!questionSets.empty() &&
                selectedSet >= 0 &&
                selectedSet < static_cast<int>(questionSets.size()) &&
                currentQuestion >= 0 &&
                currentQuestion < static_cast<int>(
                    questionSets[selectedSet].questions.size()
                    ))
            {
                return ftxui::vbox({

                    ftxui::text("MUNINN — TEST MODE")
                        | ftxui::bold
                        | ftxui::color(ftxui::Color::White),

                    ftxui::separator()
                        | ftxui::color(MuninnTheme::Border),

                    ftxui::text(
                        "QUESTION " +
                        std::to_string(currentQuestion + 1) +
                        " / " +
                        std::to_string(
                            questionSets[selectedSet].questions.size()
                        )
                    )
                        | ftxui::color(ftxui::Color::RGB(180, 180, 180)),

                    ftxui::text(
                        questionSets[selectedSet].questions[currentQuestion].text
                    )
                        | ftxui::bold
                        | ftxui::color(ftxui::Color::White),

                    ftxui::separator()
                        | ftxui::color(MuninnTheme::Border),

                    ftxui::text("Your answer:"),

                    answerInput->Render(),

                    ftxui::filler(),

                    ftxui::text("Press ESC to return")
                        | ftxui::color(ftxui::Color::RGB(180, 180, 180))

                    }) | ftxui::borderStyled(MuninnTheme::Border);
            }

            return ftxui::text("No questions available")
                | ftxui::center
                | ftxui::borderStyled(MuninnTheme::Border);
        }
    );


    // ==========================================
    // ROOT CONTAINER
    // ==========================================

    auto component = ftxui::Container::Tab({
        menuScreen,
        learningScreen,
        setsScreen,
        testScreen
        }, &currentScreen);


    // ==========================================
    // KEYBOARD EVENTS
    // ==========================================

    component |= ftxui::CatchEvent(
        [&](ftxui::Event event) {

            // ESCAPE
            if (event == ftxui::Event::Escape)
            {
                if (currentScreen != 0)
                {
                    currentScreen = 0;
                    selectedItem = 0;
                    return true;
                }
            }

            // ARROW UP
            if (event == ftxui::Event::ArrowUp)
            {
                if (currentScreen == 0 && selectedItem > 0)
                {
                    selectedItem--;
                    return true;
                }

                if (currentScreen == 2 && selectedSet > 0)
                {
                    selectedSet--;
                    return true;
                }
            }

            // ARROW DOWN
            if (event == ftxui::Event::ArrowDown)
            {
                if (currentScreen == 0 && selectedItem < 4)
                {
                    selectedItem++;
                    return true;
                }

                if (currentScreen == 2 &&
                    selectedSet + 1 < static_cast<int>(questionSets.size()))
                {
                    selectedSet++;
                    return true;
                }
            }

            // ENTER
            if (event == ftxui::Event::Return)
            {
                if (currentScreen == 0)
                {
                    if (selectedItem == 0)
                    {
                        currentScreen = 1;
                    }
                    else if (selectedItem == 1)
                    {
                        currentScreen = 2;
                    }
                    else if (selectedItem == 4)
                    {
                        screen.Exit();
                    }

                    return true;
                }

                if (currentScreen == 2 && !questionSets.empty())
                {
                    currentQuestion = 0;
                    userAnswer.clear();
                    currentScreen = 3;

                    return true;
                }
            }

            return false;
        }
    );

    // START APPLICATION
    screen.Loop(component);

    return 0;
}