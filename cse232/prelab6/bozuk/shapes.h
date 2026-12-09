#ifndef SHAPES_H
#define SHAPES_H

struct rect {
    int w;
    int h;
};

int area(struct rect r);
int perimeter(struct rect r);

#endif
