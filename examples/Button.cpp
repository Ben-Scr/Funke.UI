#include "WidgetTree.hpp"
#include <cstdio>

int main() {
    using namespace Funke::UI;
    Document document;
    WidgetTree tree;
    tree.Add({ .Id = 1, .Type = Kind::Button, .Width = 120, .Height = 40 }, "Play");
    if (!tree.Submit(document)) return 1;

    document.Layout(320, 180);
    document.Update({ .X = 60, .Y = 20, .Down = true, .Held = true }, 0);
    document.Update({ .X = 60, .Y = 20, .Up = true }, 1.f / 60);
    const auto draws = document.Paint();
    if (draws.empty()) return 1;
    std::printf("%zu draw commands\n", draws.size());

    Event events[8];
    const auto count = document.Poll(events);
    for (size_t i = 0; i < count; ++i) {
        if (events[i].Id == 1 && events[i].Type == EventType::Click) {
            std::puts("Play clicked");
            return 0;
        }
    }
    return 1;
}
