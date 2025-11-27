#include <iostream>
#include "Vector2D.h"
#include "Body.h"
#include "Integrator.h"
#include "OrbitUtils.h"

Vector2D circularOrbitVelocity(const Body& planet, const Vector2D& satellitePos, bool clockwise, float G) {
    /*
    Computes the tangential velocity for a circular orbit.

    For a circular orbit, gravity provides the centripetal force:
        F_c = m*v^2/r = G*M*m/r^2
    Satellite mass cancels, giving v = sqrt(G*M/r).
    The velocity vector is perpendicular to the radius vector (2D), 
    optionally clockwise or counterclockwise.
    */

    Vector2D r_vec = satellitePos - planet.pos; // vector from planet to satellite
    float r = r_vec.norm();                     // distance
    float v_mag = std::sqrt(G * planet.mass / r); // tangential speed

    Vector2D tangent;
    if (clockwise) {
        tangent = {r_vec.y, -r_vec.x};
    } else {
        tangent = {-r_vec.y, r_vec.x};
    }

    return tangent.normalized() * v_mag;
}