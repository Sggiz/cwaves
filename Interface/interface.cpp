
#include <stdlib.h>
#include <stdio.h>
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
    // Sliders
    Component freqSlider = Slider<float>({
            .value = &data->freq,
            .min = 20.f,
            .max = 2000.f,
            .increment = 1.f,
    }) | xflex;

    Component ampSliders = Container::Horizontal({});
    Component phaseSliders = Container::Horizontal({});
    for (int k = 0; k < NB_HARMONICS; k++) {
        Component ampSlider = Slider<float>({
                .value = &(data->amp[k]),
                .min = 0.f, .max = 1.f,
                .increment = 0.05f,
                .direction = Direction::Up
        });
        ampSliders->Add( Renderer([] {return separator();}) );
        ampSliders->Add( ampSlider | flex );

        Component phaseSlider = Slider<float>({
                .value = &(data->phase[k]),
                .min = 0.f, .max = 2.f * PI,
                .increment = 0.05f,
                .direction = Direction::Up
        });
        phaseSliders->Add( Renderer([] {return separator();}) );
        phaseSliders->Add( phaseSlider | flex );
    }
    Component sliders = Container::Vertical({
            freqSlider,
            Renderer([] {return separator();}),
            ampSliders | flex,
            Renderer([] {return separator();}),
            phaseSliders | flex
    }) | flex;


    // Forge Tab
    Component forge_tab = Renderer(sliders, [&] {
        // Graph
        int graph_dimx = 2 * screen.dimx();
        Canvas c = {graph_dimx, space_bottom};

        std::vector<int> ys(graph_dimx);
        for (int x = 0; x < graph_dimx; x++) {
            float dx = float(x + shift);
            float dy = (float)(space_bottom) / 2;

            float y = 0;
            for (int k = 0; k < NB_HARMONICS; k++) {
                y += 0.3f * data->amp[k] * sin(
                    10 *(dx / (double)graph_dimx) * (k+1) + data->phase[k]);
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
            "Exit", [] { screen.Exit(); }, ButtonOption::Animated()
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

