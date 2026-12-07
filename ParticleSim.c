#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_PARTICLES 1

//two dimensional vector.
typedef struct{
    float x;
    float y;
} Vector2;

// Two dimensional particle
typedef struct {
    Vector2 position;
    Vector2 velocity;
    float mass;
} Particle;

//Global arry of particles
Particle particles[NUM_PARTICLES];

// Prints all particles' position to the output. We could instead
// draw them on screen in a more interesting application.
void PrintParticles(){
    for (int i = 0; i < NUM_PARTICLES; ++i)
    {
        /* code */
        Particle *particle = &particles[i];
        printf("particle[%i] (%.2f, %.2f)\n",i,
            particle->position.x,particle->position.y);
    }
    
}

// Initializes all particles with random positions, zero velocities
// and 1kg mass.
void InitializeParticles(){
    for (int i = 0; i < NUM_PARTICLES; ++i)
    {
        /* code */
        particles[i].position = (Vector2){rand() % 50,rand() % 50};
        particles[i].velocity = (Vector2){0,0};
        particles[i].mass = 1;
    }
    
}

// Just applies Earth's gravity force (mass times gravity
// acceleration 9.81 m/s^2) to each particle.
Vector2 ComputeForce(Particle *particle){
    return (Vector2){0, particle->mass * -9.81};
}

void RunSimulation(){
    float totalSimulationTime = 10;
    //sim will run for 10s

    //checks time that has passed
    float currentTime = 0;

    //this the the dt so each step will take one second
    float dt =1;

    srand((unsigned)time(NULL));  // Optional: vary rand() results between runs
    InitializeParticles();
    PrintParticles();

    while (currentTime < totalSimulationTime){
        // In a real game loop, dt is measured from a
        // high-resolution timer each frame:
        // currentTime = GetTime();
        // dt = currentTime - previousTime;
        // previousTime = currentTime;

        // Production engines usually go a step further and use a
        // fixed-timestep accumulator for stability. For this tutorial we just
        // hold dt constant.

        //Tut notes above

        for (int i = 0; i < NUM_PARTICLES; ++i)
        {
            Particle *particle = &particles[i];

            Vector2 force = ComputeForce(particle);
            Vector2 acceleration = (Vector2){force.x / particle->mass , force.y / particle->mass};

            particle->velocity.x += acceleration.x * dt;
            particle->velocity.y += acceleration.y * dt;
            
            particle->position.x += particle->velocity.x * dt;
            particle->position.y += particle->velocity.y * dt;
        }
        PrintParticles();
        currentTime += dt;
        
    }
}

int main(void) {
    RunSimulation();
    return 0;
}