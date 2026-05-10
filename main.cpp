#include "Image.h"
#include "drawingModule.h"

#include <algorithm>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {
void printHelp() {
    std::cout << "Commands:\n"
              << "  help\n"
              << "  new <w> <h> [value]\n"
              << "  load <path>\n"
              << "  save <path>\n"
              << "  write <path>\n"
              << "  generate <path> <w> <h>\n"
              << "  display [maxW] [maxH]\n"
              << "  set <x> <y> <value>\n"
              << "  line <x1> <y1> <x2> <y2> <value>\n"
              << "  rect <x> <y> <w> <h> <value>\n"
              << "  circle <x> <y> <radius> <value>\n"
              << "  exit\n";
}

void fillImage(Image &img, unsigned char value) {
    for (unsigned int y = 0; y < img.height(); y++) {
        for (unsigned int x = 0; x < img.width(); x++) {
            img.at(x, y) = value;
        }
    }
}

Image generateGradient(unsigned int w, unsigned int h) {
    Image img(w, h);
    for (unsigned int y = 0; y < h; y++) {
        for (unsigned int x = 0; x < w; x++) {
            unsigned int value = static_cast<unsigned int>((x + y) % 256);
            img.at(x, y) = static_cast<unsigned char>(value);
        }
    }
    return img;
}

void displayAscii(const Image &img, unsigned int maxW, unsigned int maxH) {
    if (img.isEmpty()) {
        std::cout << "No image loaded.\n";
        return;
    }
    const std::string ramp = " .:-=+*#%@";
    unsigned int w = img.width();
    unsigned int h = img.height();

    double stepX = 1.0;
    double stepY = 1.0;
    if (maxW > 0 && w > maxW) {
        stepX = static_cast<double>(w) / static_cast<double>(maxW);
    }
    if (maxH > 0 && h > maxH) {
        stepY = static_cast<double>(h) / static_cast<double>(maxH);
    }

    for (double y = 0; y < h; y += stepY) {
        for (double x = 0; x < w; x += stepX) {
            unsigned int ix = static_cast<unsigned int>(x);
            unsigned int iy = static_cast<unsigned int>(y);
            unsigned char pixel = img.at(ix, iy);
            size_t idx = static_cast<size_t>(pixel) * (ramp.size() - 1) / 255;
            std::cout << ramp[idx];
        }
        std::cout << "\n";
    }
}
} // namespace

int main() {
    Image current;
    std::string line;

    std::cout << "Image Processing CLI. Type 'help' for commands.\n";

    while (true) {
        std::cout << "> ";
        if (!std::getline(std::cin, line)) {
            break;
        }
        if (line.empty()) {
            continue;
        }

        std::istringstream iss(line);
        std::string cmd;
        iss >> cmd;

        if (cmd == "help") {
            printHelp();
        } else if (cmd == "exit") {
            break;
        } else if (cmd == "new") {
            unsigned int w, h;
            int value = 0;
            if (!(iss >> w >> h)) {
                std::cout << "Usage: new <w> <h> [value]\n";
                continue;
            }
            if (iss >> value) {
                value = std::clamp(value, 0, 255);
            }
            current = Image(w, h);
            fillImage(current, static_cast<unsigned char>(value));
            std::cout << "Created image " << w << "x" << h << ".\n";
        } else if (cmd == "load") {
            std::string path;
            if (!(iss >> path)) {
                std::cout << "Usage: load <path>\n";
                continue;
            }
            if (current.load(path)) {
                std::cout << "Loaded " << current.width() << "x" << current.height() << ".\n";
            } else {
                std::cout << "Failed to load image.\n";
            }
        } else if (cmd == "save" || cmd == "write") {
            std::string path;
            if (!(iss >> path)) {
                std::cout << "Usage: save <path>\n";
                continue;
            }
            if (current.save(path)) {
                std::cout << "Saved image to " << path << ".\n";
            } else {
                std::cout << "Failed to save image.\n";
            }
        } else if (cmd == "generate") {
            std::string path;
            unsigned int w, h;
            if (!(iss >> path >> w >> h)) {
                std::cout << "Usage: generate <path> <w> <h>\n";
                continue;
            }
            current = generateGradient(w, h);
            if (current.save(path)) {
                std::cout << "Generated and saved " << w << "x" << h << " to " << path << ".\n";
            } else {
                std::cout << "Failed to write generated image.\n";
            }
        } else if (cmd == "display") {
            unsigned int maxW = 0;
            unsigned int maxH = 0;
            iss >> maxW >> maxH;
            displayAscii(current, maxW, maxH);
        } else if (cmd == "set") {
            unsigned int x, y;
            int value;
            if (!(iss >> x >> y >> value)) {
                std::cout << "Usage: set <x> <y> <value>\n";
                continue;
            }
            if (current.isEmpty() || x >= current.width() || y >= current.height()) {
                std::cout << "Invalid position.\n";
                continue;
            }
            current.at(x, y) = static_cast<unsigned char>(std::clamp(value, 0, 255));
        } else if (cmd == "line") {
            int x1, y1, x2, y2, value;
            if (!(iss >> x1 >> y1 >> x2 >> y2 >> value)) {
                std::cout << "Usage: line <x1> <y1> <x2> <y2> <value>\n";
                continue;
            }
            if (current.isEmpty()) {
                std::cout << "No image loaded.\n";
                continue;
            }
            drawingModule drawer(current);
            drawer.drawLine(Point(x1, y1), Point(x2, y2), static_cast<unsigned char>(std::clamp(value, 0, 255)));
        } else if (cmd == "rect") {
            int x, y, w, h, value;
            if (!(iss >> x >> y >> w >> h >> value)) {
                std::cout << "Usage: rect <x> <y> <w> <h> <value>\n";
                continue;
            }
            if (current.isEmpty()) {
                std::cout << "No image loaded.\n";
                continue;
            }
            drawingModule drawer(current);
            drawer.drawRectangle(Point(x, y), static_cast<unsigned int>(w), static_cast<unsigned int>(h),
                                 static_cast<unsigned char>(std::clamp(value, 0, 255)));
        } else if (cmd == "circle") {
            int x, y, r, value;
            if (!(iss >> x >> y >> r >> value)) {
                std::cout << "Usage: circle <x> <y> <radius> <value>\n";
                continue;
            }
            if (current.isEmpty()) {
                std::cout << "No image loaded.\n";
                continue;
            }
            drawingModule drawer(current);
            drawer.drawCircle(Point(x, y), static_cast<unsigned int>(r),
                              static_cast<unsigned char>(std::clamp(value, 0, 255)));
        } else {
            std::cout << "Unknown command. Type 'help'.\n";
        }
    }

    return 0;
}

