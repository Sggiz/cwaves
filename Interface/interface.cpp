
#include <stdlib.h>
#include <cmath>
#include <thread>

#include "ftxui/component/loop.hpp"
#include "ftxui/component/component.hpp"
#include "ftxui/component/component_base.hpp"
#include "ftxui/component/component_options.hpp"
#include "ftxui/component/screen_interactive.hpp"
#include "ftxui/dom/elements.hpp"
// #include "ftxui/screen/terminal.hpp"

#include "../data.h"

using namespace ftxui;

ScreenInteractive screen = ScreenInteractive::Fullscreen();
int shift = 0;
int space_bottom = 50;

void interfaceLoop(paTestData *data) {
    // Components sliders = Slider("freq", &data->freq, 20.f, 20000.f, 1.f)


    Component sliders = Container::Vertical({
        Slider("freq", &data->freq, 20.f, 20000.f, 1.f),
        Slider("amp", data->amp, 0.f, 1.f, 0.05f),
    }) | flex;

    // Forge Tab
    Component forge_tab = Renderer(sliders, [&] {
        // Forge menu

        // Graph
        int graph_dimx = 2 * screen.dimx();

        auto c = Canvas(graph_dimx, space_bottom);
        // c.DrawText(0, 0, "A graph");

        std::vector<int> ys(graph_dimx);
        for (int x = 0; x < graph_dimx; x++) {
            float dx = float(x - shift);
            float dy = (float)(space_bottom) / 2;

            float y = 0;
            for (int k = 0; k < NB_HARMONICS; k++) {
                y += data->amp[k] * sin(dx * data->freq * (k+1));
            }
            ys[x] = int(dy + y * dy);
        }
        for (int x = 1; x < graph_dimx - 1; x++) {
          c.DrawPointLine(x, ys[x], x + 1, ys[x + 1]);
        }

        Element graph_canvas = canvas(std::move(c)) | border;

        return vbox({ sliders->Render() | xflex, graph_canvas });
    });

    // Spinner Tab
    Component spinner_tab = Renderer([&] {
        Elements entries;
        for (int i = 0; i < 22; ++i) {
            entries.push_back(
                    spinner(i, shift / 5) | bold |
                    size(WIDTH, GREATER_THAN, 2 ) | border
            );
        }
        return hflow(std::move(entries));
    });


    // Tabs
    int tab_index = 0;
    std::vector<std::string> tab_entries = {"forge", "spinner"};
    Component tab_selection = Menu(
            &tab_entries,
            &tab_index,
            MenuOption::HorizontalAnimated()
    );
    Component tab_content = Container::Tab(
            { forge_tab, spinner_tab },
            &tab_index
    );

    Component exit_button = Button(
            "Exit", [&] { screen.Exit(); }, ButtonOption::Animated()
    );

    Component main_container = Container::Vertical({
        Container::Horizontal({tab_selection, exit_button}), tab_content
    });

    Component main_component = Renderer(main_container, [&] {
        return vbox({
            text("RAWR TESTS") | bold | hcenter,
            hbox({
                tab_selection->Render() | flex,
                exit_button->Render()
            }),
            tab_content->Render() | flex
        });

    });

    Loop loop(&screen, main_component);
    while (!loop.HasQuitted()) {
        shift++;
        screen.RequestAnimationFrame();
        loop.RunOnce();
        std::this_thread::sleep_for(std::chrono::milliseconds(1000 / 60));
    }
}

