#include "Image.h"
#include "ImageProcessing.h"
#include "Point.h"
#include "Rectangle.h"
#include "Size.h"
#include "drawingModule.h"

#include <cassert>
#include <cmath>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <stdexcept>

namespace {
int tests_run = 0;
int tests_failed = 0;

void expect(bool condition, const std::string &name) {
    tests_run++;
    if (!condition) {
        tests_failed++;
        std::cerr << "[FAIL] " << name << "\n";
    }
}

bool imagesEqual(const Image &a, const Image &b) {
    if (a.width() != b.width() || a.height() != b.height()) {
        return false;
    }
    for (unsigned int y = 0; y < a.height(); y++) {
        for (unsigned int x = 0; x < a.width(); x++) {
            if (a.at(x, y) != b.at(x, y)) {
                return false;
            }
        }
    }
    return true;
}
} // namespace

int main() {
    {
        Point p1;
        Point p2(3, 4);
        expect(p1.get_x() == 0 && p1.get_y() == 0, "Point default ctor");
        expect(p2.get_x() == 3 && p2.get_y() == 4, "Point param ctor");
        p1.set_x(7);
        p1.set_y(9);
        expect(p1.get_x() == 7 && p1.get_y() == 9, "Point setters");
    }

    {
        Size s1;
        Size s2(3, 4);
        Size s3(2, 6);
        expect(s1.get_width() == 0 && s1.get_height() == 0, "Size default ctor");
        expect(s2.get_width() == 3 && s2.get_height() == 4, "Size param ctor");
        expect(s2 == s3, "Size equality by area");
        expect(s2 >= s3 && s2 <= s3, "Size comparison equal area");
        expect(!(s2 < s3), "Size less-than equal area");
        s1.set_width(5);
        s1.set_height(2);
        expect(s1.get_width() == 5 && s1.get_height() == 2, "Size setters");
    }

    {
        Rectangle r1;
        Rectangle r2(1, 2, 3, 4);
        expect(r1.get_x() == 0 && r1.get_y() == 0, "Rectangle default ctor");
        expect(r2.get_x() == 1 && r2.get_y() == 2, "Rectangle param ctor");
        r1.set_x(5);
        r1.set_y(6);
        r1.set_width(7);
        r1.set_height(8);
        expect(r1.get_x() == 5 && r1.get_y() == 6, "Rectangle setters xy");
        expect(r1.get_width() == 7 && r1.get_height() == 8, "Rectangle setters wh");

        Rectangle r3(0, 0, 2, 2);
        Rectangle r4(3, 4, 5, 6);
        Rectangle rAnd = r3 & r4;
        Rectangle rOr = r3 | r4;
        expect(rAnd.get_x() == 0 && rAnd.get_y() == 0, "Rectangle operator& min xy");
        expect(rAnd.get_width() == 2 && rAnd.get_height() == 2, "Rectangle operator& min wh");
        expect(rOr.get_x() == 3 && rOr.get_y() == 4, "Rectangle operator| max xy");
        expect(rOr.get_width() == 5 && rOr.get_height() == 6, "Rectangle operator| max wh");

        Rectangle rShift(1, 1, 2, 2);
        rShift = rShift + Point(2, 3);
        expect(rShift.get_x() == 3 && rShift.get_y() == 4, "Rectangle operator+ shift");
        rShift = rShift - Point(1, 2);
        expect(rShift.get_x() == 2 && rShift.get_y() == 2, "Rectangle operator- shift");
    }

    {
        Image img;
        expect(img.isEmpty(), "Image default empty");

        Image img2(3, 2);
        expect(!img2.isEmpty(), "Image sized ctor");
        expect(img2.width() == 3 && img2.height() == 2, "Image width/height");
        expect(img2.size().get_width() == 3 && img2.size().get_height() == 2, "Image size()");

        img2.at(1, 1) = 200;
        expect(img2.at(1, 1) == 200, "Image at(x,y)");
        img2.at(Point(2, 0)) = 123;
        expect(img2.at(2, 0) == 123, "Image at(Point)");
        expect(img2.row(1)[1] == 200, "Image row()");

        Image zeros = Image::zeros(2, 2);
        Image ones = Image::ones(2, 2);
        expect(zeros.at(0, 0) == 0 && zeros.at(1, 1) == 0, "Image zeros");
        expect(ones.at(0, 0) == 1 && ones.at(1, 1) == 1, "Image ones");

        Image copy(img2);
        expect(imagesEqual(copy, img2), "Image copy ctor");
        Image assigned;
        assigned = img2;
        expect(imagesEqual(assigned, img2), "Image assignment");
        assigned.release();
        expect(assigned.isEmpty(), "Image release resets");

        Image sum = img2 + img2;
        expect(sum.at(1, 1) == 255, "Image operator+ clamp");
        Image diff = img2 - img2;
        expect(diff.at(1, 1) == 0, "Image operator- clamp");
        Image scaled = img2 * 2.0;
        expect(scaled.at(1, 1) == 255, "Image operator* clamp");

        bool threw = false;
        try {
            Image a(1, 1);
            Image b(2, 2);
            Image c = a + b;
            (void)c;
        } catch (const std::invalid_argument &) {
            threw = true;
        }
        expect(threw, "Image operator+ size mismatch throws");

        Image roi;
        Image base(4, 4);
        for (unsigned int y = 0; y < base.height(); y++) {
            for (unsigned int x = 0; x < base.width(); x++) {
                base.at(x, y) = static_cast<unsigned char>(x + y * 10);
            }
        }
        bool roiOk = base.getROI(roi, Rectangle(1, 1, 2, 2));
        expect(roiOk, "Image getROI returns true");
        expect(roi.width() == 2 && roi.height() == 2, "Image getROI size");
        expect(roi.at(0, 0) == base.at(1, 1), "Image getROI content");

        Image roi2;
        bool roiOk2 = base.getROI(roi2, 1, 1, 2, 2);
        expect(roiOk2, "Image getROI overload returns true");
        expect(roi2.at(1, 1) == base.at(2, 2), "Image getROI overload content");

        bool roiFail = base.getROI(roi, Rectangle(-1, 0, 2, 2));
        expect(!roiFail, "Image getROI invalid");

        std::stringstream ss;
        ss << "P2\n# comment\n3 2\n255\n0 1 2\n3 4 5\n";
        Image parsed;
        ss >> parsed;
        expect(parsed.width() == 3 && parsed.height() == 2, "Image operator>> PGM");
        expect(parsed.at(2, 1) == 5, "Image operator>> data");

        std::string tmpPath = "/tmp/test_image_save.pgm";
        expect(parsed.save(tmpPath), "Image save() PGM");
        Image loaded;
        expect(loaded.load(tmpPath), "Image load() PGM");
        expect(imagesEqual(parsed, loaded), "Image load/save roundtrip");

        Image empty;
        expect(!empty.save("/tmp/empty_image.pgm"), "Image save() empty fails");
    }

    {
        Image img(5, 5);
        drawingModule drawer(img);
        drawer.drawLine(Point(0, 0), Point(4, 4), 100);
        expect(img.at(0, 0) == 100 && img.at(4, 4) == 100, "drawingModule drawLine");

        drawer.drawRectangle(Point(1, 1), 3, 3, 200);
        expect(img.at(1, 1) == 200 && img.at(3, 3) == 200, "drawingModule drawRectangle");

        drawer.drawRectangle(Rectangle(0, 0, 2, 2), 120);
        expect(img.at(0, 0) == 120 && img.at(1, 1) == 120, "drawingModule drawRectangle Rectangle");

        drawer.drawCircle(Point(2, 2), 1, 150);
        expect(img.at(2, 1) == 150 || img.at(1, 2) == 150, "drawingModule drawCircle");
    }

    {
        Image src(3, 3);
        for (unsigned int y = 0; y < src.height(); y++) {
            for (unsigned int x = 0; x < src.width(); x++) {
                src.at(x, y) = static_cast<unsigned char>(10 * (x + y));
            }
        }
        Image dst(3, 3);

        BrightnessContrast bc(2.0f, 10.0f);
        bc.process(src, dst);
        expect(dst.at(0, 0) == 10, "BrightnessContrast process");

        GammaCorrection gamma(1.0f);
        gamma.process(src, dst);
        expect(dst.at(2, 2) == src.at(2, 2), "GammaCorrection gamma=1");

        std::vector<std::vector<float>> kernel = {
            {1, 1, 1},
            {1, 1, 1},
            {1, 1, 1}
        };
        ImageConvolution conv(kernel, meanBlurScale);
        conv.process(src, dst);
        expect(dst.at(1, 1) > 0, "ImageConvolution process");

        expect(std::abs(meanBlurScale(9.0f) - 1.0f) < 0.001f, "meanBlurScale");
        expect(std::abs(gaussianBlurScale(16.0f) - 1.0f) < 0.001f, "gaussianBlurScale");
        expect(std::abs(identityScale(5.0f) - 5.0f) < 0.001f, "identityScale");
    }

    std::cout << "Tests run: " << tests_run << ", failures: " << tests_failed << "\n";
    return tests_failed == 0 ? 0 : 1;
}
