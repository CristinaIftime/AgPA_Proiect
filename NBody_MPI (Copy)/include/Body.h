#ifndef BODY_H
#define BODY_H


struct Body {

    double mass;

    // position
    double x;
    double y;
    double z;

    // velocity
    double vx;
    double vy;
    double vz;

    // force
    double fx;
    double fy;
    double fz;
};


#endif