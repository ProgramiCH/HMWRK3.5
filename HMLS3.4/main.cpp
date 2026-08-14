#include <iostream>
#include <string>
#include <vector>

using namespace std;


class Pen {
protected:
    string color;
    int thickness;
    string type;

public:
    Pen(string color = "Black", int thickness = 1, string type = "Solid")
        : color(color), thickness(thickness), type(type) {}

    void draw() const {
        cout << "Перо [" << color << ", " << thickness << "px, " << type << "]\n";
    }
};


class Brush {
protected:
    string color;

public:
    Brush(string color = "White") : color(color) {}
    virtual ~Brush() = default;

    virtual void fill() const {
        cout << "Заливка: " << color << endl;
    }
};

class SolidBrush : public Brush {
public:
    SolidBrush(string c = "Gray") : Brush(c) {}
};

class GradientBrush : public Brush {
protected:
    vector<string> colors;
public:
    GradientBrush(const vector<string>& c) : Brush("Gradient"), colors(c) {}
};

class LinearGradientBrush : public GradientBrush {
public:
    LinearGradientBrush(const vector<string>& c) : GradientBrush(c) {}
};

class RadialGradientBrush : public GradientBrush {
public:
    RadialGradientBrush(const vector<string>& c) : GradientBrush(c) {}
};

class HatchBrush : public Brush {
    string color2;
    string pattern;
public:
    HatchBrush(string c1, string c2, string p) : Brush(c1), color2(c2), pattern(p) {}
};

class TextureBrush : public Brush {
    string imagePath;
public:
    TextureBrush(string path) : Brush("Texture"), imagePath(path) {}
};

class VisualBrush : public Brush {
    string elementId;
public:
    VisualBrush(string id) : Brush("Visual"), elementId(id) {}
};


class Geometry {
protected:
    Pen pen;
    Brush* brush;

public:
    Geometry(Pen p, Brush* b) : pen(p), brush(b) {}
    virtual ~Geometry() = default;
    virtual void render() const = 0;
};

class GeoRectangle : public Geometry {
protected:
    double w, h;
public:
    GeoRectangle(double w, double h, Pen p, Brush* b) : Geometry(p, b), w(w), h(h) {}
    void render() const override {
        cout << "Малюємо прямокутник " << w << "x" << h << endl;
        pen.draw();
        if (brush) brush->fill();
    }
};

class GeoEllipse : public Geometry {
public:
    GeoEllipse(Pen p, Brush* b) : Geometry(p, b) {}
    void render() const override { cout << "Малюємо еліпс\n"; }
};

class Polyline : public Geometry {
public:
    Polyline(Pen p, Brush* b) : Geometry(p, b) {}
    void render() const override { cout << "Малюємо ламану\n"; }
};


class Font {
protected:
    int size;
    string family;
    bool isBold;
    bool isItalic;
    bool isUnderline;
    string color;

public:
    Font(int s = 12, string f = "Arial", bool b = false, bool i = false, bool u = false, string c = "Black")
        : size(s), family(f), isBold(b), isItalic(i), isUnderline(u), color(c) {}

    void printFont() const {
        cout << "Шрифт: " << family << " " << size << "pt (" << color << ")\n";
    }
};


class Button : public GeoRectangle, public Font {
private:
    string text;

public:
    Button(string text, double w, double h, Pen p, Brush* b, Font f)
        : GeoRectangle(w, h, p, b), Font(f), text(text) {}

    void drawButton() const {
        cout << "=== Кнопка: [" << text << "] ===\n";
        render();
        printFont();
    }
};