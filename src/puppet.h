#ifndef PUPPET_H
#define PUPPET_H

#include <appstdlib.h>

#define DEFAULT_PUPPET_PARTS 10 
typedef enum PuppetPartName {
    HEAD, 
    TORSO,
    L_UPPER_ARM,
    L_FOREARM,
    R_UPPER_ARM,
    R_FOREARM,
    L_THIGH,
    L_CALF,
    R_THIGH,
    R_CALF
} PuppetPartName;

typedef struct PuppetPart {
    SDL_FPoint *joints[2];
} PuppetPart;

typedef struct Puppet {
    Uint32 nb_parts;
    Uint32 nb_joints;
    SDL_FPoint *joints;
    PuppetPart *parts;
} Puppet;

void init_default_puppet(Puppet *p, const SDL_FRect *dst);
void clear_puppet(Puppet *p);
void render_puppet(SDL_Renderer *r, const Puppet *p);

#endif

























