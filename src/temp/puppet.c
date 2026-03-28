#include <puppet.h>

static Uint32 find_linked_anchor(const Anchor *src_a, const Anchor *a) {
    for (Uint32 i = 0; i < src_a->nb_link; i++) {
        if (src_a->links[i] == a)
            return i;
    }
    return src_a->nb_link;
}

static void remove_link(Anchor *a, const Uint32 idx) {
    if (!a || idx >= a->nb_link || !a->nb_link)
        return;

    for (Uint32 i = idx; i + 1 < a->nb_link; i++)
        a->links[i] = a->links[i + 1]; 
    a->nb_link--;
    a->links[a->nb_link] = NULL;
}

static void unlink_all_anchors(Anchor *a) {
    if (!a->nb_link)
        return;
    for (Uint32 i = 0; i < a->nb_link; i++) {
        Uint32 aidx = find_linked_anchor(a->links[i], a);
        remove_link(a->links[i], aidx);
    }
}

void init_anchor(Anchor *a, const float x, const float y) {
    a->loc.x = x;
    a->loc.y = y;
    a->nb_link = 0;
    a->links_cap = ANCHOR_DEFAULT_LINK_CAPACITY;
    a->links = SDL_calloc(ANCHOR_DEFAULT_LINK_CAPACITY, sizeof(Anchor *));
}

void clean_anchor(Anchor *a) {
    if (!a)
        return;
    unlink_all_anchors(a);
    SDL_free(a->links);
    SDL_memset(a, 0, sizeof(Anchor));
}

static bool realloc_anchor_links(Anchor *a) {
    if (!a)
        return false;
    Uint32 recap = a->links_cap * 2;
    Anchor **relinks = SDL_realloc(a->links, sizeof(Anchor *) * recap);
    if (!relinks)
        return false;
    SDL_memset(relinks + a->nb_link, 0, sizeof(Anchor *) * (recap - a->nb_link));
    a->links = relinks;
    a->links_cap = recap;
    return true;
}
bool anchor_link_to(Anchor *a, Anchor *o) {
    if (!a || !o)
        return false;
    if (a->nb_link == a->links_cap && !realloc_anchor_links(a))
        return false;
    if (o->nb_link == o->links_cap && !realloc_anchor_links(o))
        return false;
    a->links[a->nb_link] = o;
    a->nb_link++;
    o->links[o->nb_link] = a;
    o->nb_link++;
    return true;
}
static void init_pupet_parts(Puppet *pup, const SDL_FRect *dst) {
    float heads_size = dst->h / 8;
    float center_x = dst->w / 2;
    pup->nb_parts = DEFAULT_PUPPET_PARTS;
    pup->parts = SDL_malloc(sizeof(PuppetPart) * DEFAULT_PUPPET_PARTS);
    pup->parts[HEAD].nb_anchors = 1;
    pup->parts[HEAD].anchors = SDL_malloc(sizeof(Anchor));
    init_anchor(&pup->parts[HEAD].anchors[0],
               dst->x + center_x, dst->y + heads_size / 2);

    pup->parts[TORSO].nb_anchors = 2;
    pup->parts[TORSO].anchors = SDL_malloc(sizeof(Anchor) * 2);
    init_anchor(&pup->parts[TORSO].anchors[0],
                dst->x + center_x, dst->y + heads_size + heads_size / 3);
    init_anchor(&pup->parts[TORSO].anchors[1],
                dst->x + center_x, dst->y + heads_size * 3 + heads_size / 2);

    pup->parts[LEFT_ARM].nb_anchors = 3;
    pup->parts[LEFT_ARM].anchors = SDL_malloc(sizeof(Anchor) * 3);
    init_anchor(&pup->parts[LEFT_ARM].anchors[0],
                dst->x + (center_x - heads_size), dst->y + heads_size + (heads_size / 3));
    init_anchor(&pup->parts[LEFT_ARM].anchors[1],
                dst->x + center_x - heads_size, dst->y + (heads_size * 3));
    init_anchor(&pup->parts[LEFT_ARM].anchors[2],
                dst->x + center_x - heads_size, dst->y + (heads_size * 4));

    pup->parts[RIGHT_ARM].nb_anchors = 3;
    pup->parts[RIGHT_ARM].anchors = SDL_malloc(sizeof(Anchor) * 3);
    init_anchor(&pup->parts[RIGHT_ARM].anchors[0],
                dst->x + (center_x + heads_size), dst->y + heads_size + (heads_size / 3));
    init_anchor(&pup->parts[RIGHT_ARM].anchors[1],
                dst->x + center_x + heads_size, dst->y + (heads_size * 3));
    init_anchor(&pup->parts[RIGHT_ARM].anchors[2],
                dst->x + center_x + heads_size, dst->y + (heads_size * 4));

    pup->parts[LEFT_LEG].nb_anchors = 3;
    pup->parts[LEFT_LEG].anchors = SDL_malloc(sizeof(Anchor) * 3);
    init_anchor(&pup->parts[LEFT_LEG].anchors[0],
                dst->x + center_x  - (heads_size / 4), dst->y + heads_size * 4);
    init_anchor(&pup->parts[LEFT_LEG].anchors[1],
                dst->x + center_x - (heads_size / 4), dst->y + heads_size * 6);
    init_anchor(&pup->parts[LEFT_LEG].anchors[2],
                dst->x + center_x - (heads_size / 4), dst->y + heads_size * 8);

    pup->parts[RIGHT_LEG].nb_anchors = 3;
    pup->parts[RIGHT_LEG].anchors = SDL_malloc(sizeof(Anchor) * 3);
    init_anchor(&pup->parts[RIGHT_LEG].anchors[0],
                dst->x + center_x  + (heads_size / 4),dst->y + heads_size * 4);
    init_anchor(&pup->parts[RIGHT_LEG].anchors[1],
                dst->x + center_x + (heads_size / 4),dst->y + heads_size * 6);
    init_anchor(&pup->parts[RIGHT_LEG].anchors[2],
                dst->x + center_x + (heads_size / 4), dst->y + heads_size * 8);
}

static void link_puppet_parts(Puppet *pup) {
    anchor_link_to(&pup->parts[HEAD].anchors[0], &pup->parts[TORSO].anchors[0]);  

    anchor_link_to(&pup->parts[TORSO].anchors[0], &pup->parts[TORSO].anchors[1]);
    anchor_link_to(&pup->parts[TORSO].anchors[0], &pup->parts[LEFT_ARM].anchors[0]);
    anchor_link_to(&pup->parts[TORSO].anchors[0], &pup->parts[RIGHT_ARM].anchors[0]);
    anchor_link_to(&pup->parts[TORSO].anchors[1], &pup->parts[LEFT_LEG].anchors[0]);
    anchor_link_to(&pup->parts[TORSO].anchors[1], &pup->parts[RIGHT_LEG].anchors[0]);

    anchor_link_to(&pup->parts[LEFT_ARM].anchors[0], &pup->parts[LEFT_ARM].anchors[1]);
    anchor_link_to(&pup->parts[LEFT_ARM].anchors[1], &pup->parts[LEFT_ARM].anchors[2]);

    anchor_link_to(&pup->parts[RIGHT_ARM].anchors[0], &pup->parts[RIGHT_ARM].anchors[1]);
    anchor_link_to(&pup->parts[RIGHT_ARM].anchors[1], &pup->parts[RIGHT_ARM].anchors[2]);

    anchor_link_to(&pup->parts[LEFT_LEG].anchors[0], &pup->parts[LEFT_LEG].anchors[1]);
    anchor_link_to(&pup->parts[LEFT_LEG].anchors[1], &pup->parts[LEFT_LEG].anchors[2]);
    
    anchor_link_to(&pup->parts[RIGHT_LEG].anchors[0], &pup->parts[RIGHT_LEG].anchors[1]);
    anchor_link_to(&pup->parts[RIGHT_LEG].anchors[1], &pup->parts[RIGHT_LEG].anchors[2]);
}

Puppet *create_default_puppet(const SDL_FRect *dst) {
    Puppet *pup = SDL_malloc(sizeof(Puppet));
    init_pupet_parts(pup, dst);
    link_puppet_parts(pup);
    return pup;
}

void destroy_puppet(Puppet **pup) {
    if (!pup || !*pup)
        return;
    for (Uint32 i = 0; i < (*pup)->nb_parts; i++) {
        for (Uint32 j = 0; j < (*pup)->parts[i].nb_anchors; j++)
            clean_anchor(&(*pup)->parts[i].anchors[j]);
        SDL_free((*pup)->parts[i].anchors);
        
    }
    
    SDL_free((*pup)->parts);
    SDL_free(*pup);
    *pup = NULL;
}

static void create_puppet_anchor_rect(Puppet *pup, SDL_FRect *rects, const Uint32 *total_anchors) {
    Uint32 rect_idx = 0;
    for (Uint32 i = 0; i < pup->nb_parts; i++) {
        for (Uint32 j = 0; j < pup->parts[i].nb_anchors; j++) {
            if (rect_idx >= *total_anchors)
                return;
            rects[rect_idx].x = pup->parts[i].anchors[j].loc.x - 3;
            rects[rect_idx].y = pup->parts[i].anchors[j].loc.y - 3;
            rects[rect_idx].w = 7;
            rects[rect_idx].h = 7;
            rect_idx++;
        }
    }
}

static Uint32 get_puppet_total_anchors(Puppet *pup) {
    Uint32 ret = 0;
    for (Uint32 i = 0; i < pup->nb_parts; i++)
        ret += pup->parts[i].nb_anchors;
    return ret;
}

static void render_link_lines(SDL_Renderer *r, const Anchor *a, const Anchor *o) {
    for (Uint32 i = 0; i < a->nb_link; i++) {
        if (a->links[i] == o)
            continue;
        render_link_lines(r, a->links[i], a);
        SDL_RenderLine(r, a->loc.x, a->loc.y, a->links[i]->loc.x, a->links[i]->loc.y);
    }
}

void render_puppet(SDL_Renderer *renderer, Puppet *pup) {
    Uint32 total_anchors = get_puppet_total_anchors(pup);
    SDL_FRect rects[total_anchors];
    create_puppet_anchor_rect(pup, rects, &total_anchors);

    SET_RENDER_COLOR_RGBA(renderer, RGBA_GREEN);
    render_link_lines(renderer, &pup->parts[HEAD].anchors[0], NULL);

    SET_RENDER_COLOR_RGBA(renderer, RGBA_RED);
    SDL_RenderFillRects(renderer, rects, total_anchors);
}
























