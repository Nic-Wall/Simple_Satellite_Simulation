#include <string>
#include <cmath>
#include <vector>
#include <algorithm>
#include <stdexcept>

struct coordinate {double x, y, z;};
const double G= 6.673 * pow(10, -11);  //Gravitational constant

//Forward declaration of solarsystem (used to track the solarsystem in which a body is present)
class solarsystem;

class body {    //Holds data concerning bodies
    public:
        //Constructor (default)
        body() : name("body"), mass(0), radius(0), position({0,0,0}), velocity({0,0,0}), color(0xffffff) {};
        body(std::string n, double m, double r, coordinate p, coordinate v, unsigned int c) : name(n), mass(m), radius(r), position(p), velocity(v), color(c) {};
        //Public Variables
        std::string name;                       //Name of the body (used as a unique identifier)
        double mass;                             //Mass of the body (kg)
        double radius;                           //Radius of the body (used to draw the sphere) (m)
        coordinate position;                    //Position of the body in relation to the exact center (0,0,0) of the system (m)
        coordinate velocity;          //Velocity of the body in the direction of the x, y, and z axis (m/s)
        unsigned int color;
        solarsystem* resident_system= nullptr;  //System in which the body resides (used to verify the body exists within the sytem)
        
        //Used to compare the body class with another (verified via a unique name)
        bool operator==(const body& other) const {return name == other.name;}

    private:
        bool in_orbit= false;

};

class solarsystem { //Performs calculations using the data stored in body's
    public:
        //Constructor (default)
        solarsystem() : name("solarsystem") {};
        solarsystem(std::string n) : name(n) {};
        //Public Variables
        std::string name;
        double delta_time= 0;   //How quickly time passes (only positive for now)
        int body_count= 0;  //Tracks the count of all bodies in the solarsystem
    
        //Adds a body to the solarsystem
        void add_body(body* candidate) {
            if(body_count > 0) {    //No need to check for repeat names if no names currently exist in the solarsystem
                for(int i= 0; i <= body_count-1; i++) {
                    if(candidate->name == bodies.at(i)->name) {
                        throw std::invalid_argument("Bodies cannot share the same name as another in its system");
                    }
                }
            }
            bodies.push_back(candidate);
            barycenter_mass += candidate->mass;
            order_bodies();
            body_count++;
            candidate->resident_system= this;
            calc_barycenter();
        }
        //Removes body from the solarsystem
        void remove_body(body* candidate) {
            auto it= std::find(bodies.begin(), bodies.end(), candidate);
            if(it != bodies.end()) {
                barycenter_mass -= candidate->mass;
                candidate->resident_system= nullptr;
                delete *it;
                bodies.erase(it);
                body_count--;
            }
            calc_barycenter();
        }
        //Removes all bodies from the solarsystem
        void clear_system() {
            for(auto b : bodies) {
                delete b;   //Free memory from each body
            }
            bodies.clear();
            body_count= 0;
            barycenter_mass= 0;
            barycenter_pos = {0,0,0};
        }
        //Calculates the position of bodies given their variables
        void calc_bodies_positions() {
            if(body_count <= 0) {
                throw std::invalid_argument("Position of bodies cannot be calculated on non-existent bodies (are there bodies in the solarsystem?)");
            }
            else {
                //https://math.stackexchange.com/questions/2244916/equations-of-motion-for-the-n-body-problem
                //https://en.wikipedia.org/wiki/N-body_problem
                //Itterating through every object in the system
                for(int i= 1; i < body_count; i++) {
                    coordinate grav_force= {0,0,0};
                    //Performing calculations on body (i) based on every other body in the system (j)
                    for(int j= 0; j < body_count; j++) {
                        if(j == i) {continue;}    //Skip itself
                        else {
                            //Calculate distance between bodies j and i for the coordinate vector (body(j).coord - body(i).coord (where coord is x, y, or z))
                            coordinate distance= {0,0,0};
                            distance.x = (bodies[j]->position.x - bodies[i]->position.x);
                            distance.y = (bodies[j]->position.y - bodies[i]->position.y);
                            distance.z = (bodies[j]->position.z - bodies[i]->position.z);
                            //Calculate the magnitude of the distance between body j and body i (l2 norm)
                            double mag_dist= sqrt(pow(distance.x, 2) + pow(distance.y, 2) + pow(distance.z, 2));                           
                            //Calculate the gravitational force induced on by body i by bodies j (G * body(i).mass * body(j).mass * dist.coord / mag_dist)
                            grav_force.x += (G * bodies[i]->mass * bodies[j]->mass * distance.x) / pow(mag_dist, 3);
                            grav_force.y += (G * bodies[i]->mass * bodies[j]->mass * distance.y) / pow(mag_dist, 3);
                            grav_force.z += (G * bodies[i]->mass * bodies[j]->mass * distance.z) / pow(mag_dist, 3);
                        }
                    }
                    //Calculate acceleration of body i based on the grav_force of bodies j (body(i).mass * acceleration.coord = grav_force.coord MEANING grav_force.coord / body(i).mass = acceleration.coord)
                    bodies[i]->velocity.x += grav_force.x / bodies[i]->mass * delta_time;
                    bodies[i]->velocity.y += grav_force.y / bodies[i]->mass * delta_time;
                    bodies[i]->velocity.z += grav_force.z / bodies[i]->mass * delta_time;       
                    //Calculate position based on the new velocity
                    bodies[i]->position.x += bodies[i]->velocity.x * delta_time;
                    bodies[i]->position.y += bodies[i]->velocity.y * delta_time;
                    bodies[i]->position.z += bodies[i]->velocity.z * delta_time;
                }
            }
            //calc_barycenter();  //Re-calc barycenter based on new position(s)
        }
        void move_time() {
            current_time += delta_time;
        }
        double get_current_time() {
            return current_time;
        }
        double get_barycenter_mass() {
            return barycenter_mass;
        }
        coordinate get_barycenter_pos() {
            return barycenter_pos;
        }
        const std::vector<body*> get_bodies() {
            return bodies;
        }

    private:
        //Private Variables
        std::vector<body*> bodies;   //Tracks all bodies in the solarsystem
        coordinate barycenter_pos= {0,0,0};
        double barycenter_mass= 0;
        double current_time= 0;     //Current time

        //Used to compare bodies via their mass
        static bool comp(const body* a, const body* b) {return (a->mass >= b->mass);}
        //Orders the bodies vector based on greatest_mass to less_greatest_mass
        void order_bodies() {
            std::sort(bodies.begin(), bodies.end(), solarsystem::comp);
        }
        //Verifies if the body is in the solarsystem
        bool in_system(body* candidate) {
            for(int i= 0; i <= body_count-1; i++) {
                if(candidate == bodies.at(i)) {
                    return true;
                }
            }
            return false;
        }

        void calc_barycenter() {
            //https://www.quora.com/Is-it-possible-to-calculate-the-barycenter-of-a-planet-with-several-moons
            //Not followed exactly but used as reference
            for(int i= 0; i < body_count; i++) {
                barycenter_pos.x = (bodies[i]->mass * bodies[i]->position.x);
                barycenter_pos.y = (bodies[i]->mass * bodies[i]->position.y);
                barycenter_pos.z = (bodies[i]->mass * bodies[i]->position.z);
            }
            barycenter_pos.x /= barycenter_mass;
            barycenter_pos.y /= barycenter_mass;
            barycenter_pos.z /= barycenter_mass;
        }
};
