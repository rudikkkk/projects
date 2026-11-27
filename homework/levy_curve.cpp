// Draw a Levy C curve fractal

#include <algorithm>
#include <cmath>
#include <exception>
#include <iostream>
#include <iterator>
#include <list>
#include <string>

#include <Graph_lib/Graph.h>
#include <Graph_lib/Simple_window.h>

#include <poly/poly.h>
#include <vec/vec2d.h>

using namespace Graph_lib;

/**
 * Apply Levy C fractal for each segment of an open polyline.
 *
 * Every segment prev--curr is replaced by two legs of a right isosceles
 * triangle, so its length is reduced by sqrt(2):
 *
 *   prev        curr
 *     x         x
 *      \       /
 *       \     /
 *        \   /
 *         \ /
 *          o apex
 *
 * @param curve - open polyline as points list
 */
void levy_fractal_step(std::list<Vec2d> &curve) {
    auto prev = curve.begin();
    for (auto curr = std::next(prev); curr != curve.end(); ++curr) {
        auto apex =
            lerp(*prev, rotated(pi / 4, *curr, *prev), 1. / std::sqrt(2));
        curve.insert(curr, apex);
        prev = curr;
    }
}

auto max_edge_length(const std::list<Vec2d> &curve) {
    double d = 0.; // maximum edge length
    auto prev = curve.begin();
    for (auto curr = std::next(prev); curr != curve.end(); ++curr) {
        d = std::max(d, length(*curr - *prev));
        prev = curr;
    }
    return d;
}

void draw_levy_curve(int w) {
    Simple_window win{Point{100, 100}, w, w, "Levy C curve"};

    double len = 0.4 * w;
    std::list<Vec2d> curve{{0.3 * w, 0.35 * w}, {0.3 * w + len, 0.35 * w}};

    Vec2d c{w / 2., w / 2.}; // window center
    Text n_steps{as_point(c), "0"};
    n_steps.set_color(Color::blue);
    win.attach(n_steps);

    for (bool is_fine = false; !is_fine;) {
        Open_polyline shape;
        append(shape, curve);
        shape.set_color(Color::blue);

        levy_fractal_step(curve);
        is_fine = max_edge_length(curve) < 1.0;
        if (is_fine)
            n_steps.set_color(Color::red);

        win.attach(shape);
        win.wait_for_button();

        win.detach(shape);
        n_steps.set_label(std::to_string(std::stoi(n_steps.label()) + 1));
    }
}

void help(const char prog[]) {
    std::cerr << "Generate Levy C curve fractal\n\n"
                 "Usage: "
              << prog << " [-h|--help] [window width]\n"
              << std::endl;
}

int main(int argc, char *argv[]) try {
    int w = 410; // window width

    // handle command line arguments
    if (argc > 1)
        w = std::stoi(argv[1]);
    if (argc > 2) // unexpectedly too much arguments
    {
        help(argv[0]);
        return 2;
    }

    draw_levy_curve(w);
} catch (std::invalid_argument &e) {
    // check if user asks help
    for (int i = 1; i < argc; ++i) {
        std::string arg{argv[i]};
        if (arg == "-h" || arg == "--help") {
            help(argv[0]);
            return 2;
        }
    }

    // else expected an integer
    std::cerr << e.what() << ": not an integer\n" << std::endl;
    return 2;
} catch (std::exception &e) {
    std::cerr << e.what() << std::endl;
    return 1;
} catch (...) {
    std::cerr << "Oops, something went wrong..." << std::endl;
    return 2;
}
