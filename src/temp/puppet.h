#ifndef PUPPET_H
#define PUPPET_H

#include <appstdlib.h>

#define DEFAULT_PUPPET_PARTS 6 

typedef enum {
    HEAD,
    TORSO,
    LEFT_ARM,
    RIGHT_ARM,
    LEFT_LEG,
    RIGHT_LEG
} DefaultPuppetPart; 

#define ANCHOR_DEFAULT_LINK_CAPACITY 2

typedef struct Anchor {
    SDL_FPoint loc;
    Uint32 links_cap;
    Uint32 nb_link;
    struct Anchor **links;
} Anchor;

void init_anchor(Anchor *a, const float x, const float y);
void clean_anchor(Anchor *a);
bool anchor_link_to(Anchor *a, Anchor *o);

typedef struct PuppetPart {
    Anchor *anchors;
    Uint32 nb_anchors;
} PuppetPart;

typedef struct Puppet {
    PuppetPart *parts;
    Uint32 nb_parts;
} Puppet;

Puppet *create_default_puppet(const SDL_FRect *dst);
void destroy_puppet(Puppet **pup);
void render_puppet(SDL_Renderer *renderer, Puppet *pup);

#endif

























