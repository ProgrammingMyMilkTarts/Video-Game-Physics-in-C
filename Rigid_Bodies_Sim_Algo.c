#include <stdio.h>
#define _USE_MATH_DEFINES
#include <math.h>
#include <stdlib.h>
#include <time.h>


typedef struct{
    float x;
    float y;
} Vector2;

#define NUM_RIGID_BODIES 1

//two dimensional vector.
// typedef struct{
//     float x;
//     float y;
// } Vector2;

typedef struct{
    float width;
    float height;
    float mass;
    float momentOfInertia;
} BoxShape;

//calc th einertia of a box shape 
//and store it in the moment of interia
void CalculateBoxInertia(BoxShape *BoxShape){
    float m = BoxShape->mass;
    float w = BoxShape->width;
    float h = BoxShape->height;
    BoxShape -> momentOfInertia = m* (w*w + h*h)/12;
}

// Two dimensional rigid body
typedef struct {
    Vector2 position;
    Vector2 linearVelocity;
    float angle;
    float angularVelocity;
    Vector2 force;
    float torque;
    BoxShape shape;
} RigidBody;

//global array of rigid bodies
RigidBody rigidBodies[NUM_RIGID_BODIES];

//Prints the pos and angle of each body on the output
//we could instead draw them on screen
void PrintRigidBodies(){
    for (int i = 0; i < NUM_RIGID_BODIES; i++)
    {
        RigidBody *rigidBody = &rigidBodies[i];
        printf("body[%i] p = (%.2f,%.2f), a = %.2f\n",i,
        rigidBody->position.x,rigidBody->position.y,rigidBody->angle);
    }
    
}

//initalize rigid bodies with random pos and angles
//xero inear and ang velocities 
//box shape also random
void InitializeRigidBodies(){
    for (int i = 0; i < NUM_RIGID_BODIES; ++i)              
    {   
        RigidBody *RigidBody = &rigidBodies[i];

        RigidBody->position = (Vector2){rand() % 50, rand() % 50 };
        RigidBody->angle = (rand()%360)/360.f * M_PI * 2;
        RigidBody->linearVelocity = (Vector2){0,0};
        RigidBody->angularVelocity = 0;

        BoxShape shape;
        shape.mass = 10;
        shape.width = 1 + rand() % 2;
        shape.height = 1 + rand() % 2;
        CalculateBoxInertia(&shape);
        RigidBody->shape = shape;

    }    
}

//applies a force at a point in the body, inducing some torque/
void ComputeForceAndTorque(RigidBody *RigidBody){
    Vector2 f = (Vector2){0,100};
    RigidBody->force = f;

    //r is the 'arm vector' that goes from the 
    //center of mass to the point of force applicaiton
    Vector2 r = (Vector2){RigidBody->shape.width / 2,
        RigidBody->shape.height / 2};

    RigidBody->torque = r.x * f.y - r.y * f.x;
}

void RunRigidBodySimulation(){
    float totalSimTime = 10;
    float currentTime =0;
    float dt = 1;

    srand((unsigned)time(NULL));
    InitializeRigidBodies();
    PrintRigidBodies();

    while(currentTime<totalSimTime){
        for (int i = 0; i < NUM_RIGID_BODIES; ++i)
        {
            RigidBody *rigidBody = &rigidBodies[i]; 
            ComputeForceAndTorque(rigidBody); 

            Vector2 LinearAcceleration = 
                (Vector2){rigidBody->force.x/rigidBody->shape.mass
                ,rigidBody->force.y/rigidBody->shape.mass};

            rigidBody->linearVelocity.x += LinearAcceleration.x * dt;
            rigidBody->linearVelocity.y += LinearAcceleration.y * dt;

            rigidBody->position.x += rigidBody->linearVelocity.x * dt;
            rigidBody->position.y += rigidBody->linearVelocity.y * dt;

            float angularAcceleration = rigidBody->torque/
                rigidBody->shape.momentOfInertia;
            
            rigidBody->angularVelocity += angularAcceleration * dt;
            rigidBody->angle += rigidBody->angularVelocity * dt;

        }           

        PrintRigidBodies();
        currentTime += dt;

        

    }
}


int main(void) {
    RunRigidBodySimulation();
    return 0;
}