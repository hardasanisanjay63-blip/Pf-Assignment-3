#include <stdio.h>
#include <stdlib.h>
#include <math.h>

/* Shape types and property types */
enum { DOT = 0, LINE = 1, TRIANGLE = 2, SQUARE = 3, RECTANGLE = 4 };
enum { AREA = 1, PERIMETER = 2, DISTANCE = 3 };

/* Shape structures */
typedef struct { int type; float x, y; } Dot;
typedef struct { int type; float x1, y1, x2, y2; } Line;
typedef struct { int type; float x1, y1, x2, y2, x3, y3; } Triangle;
typedef struct { int type; float x, y, width, height; } Rectangle;
typedef struct { int type; float x, y, side; } Square;

/* Calculate the distance between two points */
float dist(float x1, float y1, float x2, float y2) {
    return sqrtf((x2 - x1) * (x2 - x1) +
                 (y2 - y1) * (y2 - y1));
}

/* Calculate a requested property for any supported shape */
float calculateProperty(void *shapePtr, int propertyType) {
    if (!shapePtr) return 0;

    /* The first field identifies the shape type */
    int type = *(int *)shapePtr;
            
                switch (type) {
                    case DOT: {
                        Dot *s = shapePtr;
            
                        if (propertyType == DISTANCE)
                            return dist(0, 0, s->x, s->y);
            
                        return 0;
                    }
            
                    case LINE: {
                        Line *s = shapePtr;
            
                        if (propertyType == PERIMETER)
                            return dist(s->x1, s->y1, s->x2, s->y2);
            
                        if (propertyType == DISTANCE)
                            return dist(0, 0, s->x1, s->y1);
            
                        return 0;
                    }

case TRIANGLE: {
    Triangle *s = shapePtr;

    float a = dist(s->x1, s->y1, s->x2, s->y2);
    float b = dist(s->x2, s->y2, s->x3, s->y3);
    float c = dist(s->x3, s->y3, s->x1, s->y1);

    if (propertyType == PERIMETER)
        return a + b + c;

    if (propertyType == AREA) {
        float cross = (s->x2 - s->x1) * (s->y3 - s->y1) -
                              (s->y2 - s->y1) * (s->x3 - s->x1);

                return fabsf(cross) / 2.0f;
            }

            if (propertyType == DISTANCE)
                return dist(0, 0, s->x1, s->y1);

            return 0;
        }

        case SQUARE: {
            Square *s = shapePtr;

            if (propertyType == AREA)
                return s->side * s->side;

            if (propertyType == PERIMETER)
                return 4 * s->side;

            if (propertyType == DISTANCE)
                return dist(0, 0, s->x, s->y);

            return 0;
        }

        case RECTANGLE: {
            Rectangle *s = shapePtr;

            if (propertyType == AREA)
                return s->width * s->height;

            if (propertyType == PERIMETER)
                return 2 * (s->width + s->height);

            if (propertyType == DISTANCE)
                return dist(0, 0, s->x, s->y);

            return 0;
        }

        default:
            return 0;
    }
}

int main(void) {
    /* Store different shapes using generic pointers */
    void *shapes[5] = {0};

    Dot *d = malloc(sizeof(Dot));
    Line *l = malloc(sizeof(Line));
    Triangle *t = malloc(sizeof(Triangle));
    Square *s = malloc(sizeof(Square));
    Rectangle *r = malloc(sizeof(Rectangle));

    /* Check whether all memory allocations succeeded */
    if (!d || !l || !t || !s || !r) {
        puts("Memory allocation failed.");

        free(d);
        free(l);
        free(t);
        free(s);
        free(r);

        return 1;
    }

    /* Initialize the shapes */
    *d = (Dot){DOT, 3, 4};
    *l = (Line){LINE, 0, 0, 3, 4};
    *t = (Triangle){TRIANGLE, 0, 0, 4, 0, 0, 3};
    *s = (Square){SQUARE, 1, 1, 5};
    *r = (Rectangle){RECTANGLE, 2, 2, 6, 3};

    shapes[0] = d;
    shapes[1] = l;
    shapes[2] = t;
    shapes[3] = s;
    shapes[4] = r;

    const char *names[5] = {
        "Dot", "Line", "Triangle", "Square", "Rectangle"
    };

    /* Display the appropriate properties for each shape */
    for (int i = 0; i < 5; i++) {
        int type = *(int *)shapes[i];

        printf("%s (type %d): ", names[i], type);

        if (type == DOT) {
            printf("distance = %.2f\n",
                   calculateProperty(shapes[i], DISTANCE));
        } else if (type == LINE) {
            printf("length = %.2f\n",
                   calculateProperty(shapes[i], PERIMETER));
        } else {
            printf("area = %.2f, perimeter = %.2f\n",
                   calculateProperty(shapes[i], AREA),
                   calculateProperty(shapes[i], PERIMETER));
        }
    }

    /* Release all allocated memory */
    for (int i = 0; i < 5; i++)
        free(shapes[i]);

    return 0;
}
