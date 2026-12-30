# AllegroLibraryModule

A C++23 module wrapper for Allegro 5.

## Example

```cpp
import std;
import allegro;

int main()
{
    if (!al::init())
    {
        std::cerr << "Failed to initialize Allegro.\n";
        return 1;
    }

    if (!al::install_keyboard())
    {
        std::cerr << "Failed to initialize the keyboard.\n";
        return 1;
    }

    auto display = al::create_display(640, 480);
    if (!display)
    {
        std::cerr << "Failed to create the display.\n";
        return 1;
    }

    auto queue = al::create_event_queue();
    al::register_event_source(queue, al::get_display_event_source(display));
    al::register_event_source(queue, al::get_keyboard_event_source());

    bool running = true;
    while (running)
    {
        ALLEGRO::EVENT event{};
        al::wait_for_event(queue, event);

        if (event.type == ALLEGRO::EVENT_TYPE_DISPLAY_CLOSE)
        {
            running = false;
        }
        else if (event.type == ALLEGRO::EVENT_TYPE_KEY_DOWN &&
                 event.keyboard.keycode == ALLEGRO::KEY_ESCAPE)
        {
            running = false;
        }

        al::clear_to_color(al::map_rgb(32, 64, 96));
        al::flip_display();
    }

    return 0;
}
```

Add `modules/allegro.ixx` and the modules in `modules/partitions` to a C++23 Visual Studio project. Enable C++ Modules and set **Build Stl Modules** to **Yes**.