#include <puppet.h>

static void init_default_proportions(Puppet *p, const  SDL_FRect *dst) {
    float head_h = dst->h / 8;
    float head_w = head_h * 2 / 3;
    float CW = dst->w / 2;
    Uint32 joint_idx = 0;

    p->parts[HEAD].joints[0] = &p->joints[joint_idx++];
    p->parts[HEAD].joints[0]->x = dst->x + CW;
    p->parts[HEAD].joints[0]->y = dst->y + (head_h / 2);

    p->parts[HEAD].joints[1] = &p->joints[joint_idx++];
    p->parts[HEAD].joints[1]->x = dst->x + CW;
    p->parts[HEAD].joints[1]->y = dst->y + (head_h * 4 / 3);

    p->parts[TORSO].joints[0] = p->parts[HEAD].joints[1];
    p->parts[TORSO].joints[1] = &p->joints[joint_idx++];
    p->parts[TORSO].joints[1]->x = dst->x + CW;
    p->parts[TORSO].joints[1]->y = dst->y + (head_h * 3);

    p->parts[L_UPPER_ARM].joints[0] = p->parts[TORSO].joints[0];
    p->parts[L_UPPER_ARM].joints[1] = &p->joints[joint_idx++];
    p->parts[L_UPPER_ARM].joints[1]->x = dst->x + CW - (head_w * 3 / 2) ;
    p->parts[L_UPPER_ARM].joints[1]->y = dst->y + (head_h * 3);

    p->parts[L_FOREARM].joints[0] = p->parts[L_UPPER_ARM].joints[1];
    p->parts[L_FOREARM].joints[1] = &p->joints[joint_idx++];
    p->parts[L_FOREARM].joints[1]->x = dst->x + CW - (head_w * 3 / 2);
    p->parts[L_FOREARM].joints[1]->y = dst->y + head_h * 4;

    p->parts[R_UPPER_ARM].joints[0] = p->parts[TORSO].joints[0];
    p->parts[R_UPPER_ARM].joints[1] = &p->joints[joint_idx++];
    p->parts[R_UPPER_ARM].joints[1]->x = dst->x + CW + (head_w * 3 / 2); 
    p->parts[R_UPPER_ARM].joints[1]->y = dst->y + (head_h * 3);

    p->parts[R_FOREARM].joints[0] = p->parts[R_UPPER_ARM].joints[1];
    p->parts[R_FOREARM].joints[1] = &p->joints[joint_idx++];
    p->parts[R_FOREARM].joints[1]->x = dst->x + CW + (head_w * 3 / 2);
    p->parts[R_FOREARM].joints[1]->y = dst->y + (head_h * 4);

    p->parts[L_THIGH].joints[0] = p->parts[TORSO].joints[1];
    p->parts[L_THIGH].joints[1] = &p->joints[joint_idx++];
    p->parts[L_THIGH].joints[1]->x = dst->x + CW - (head_w / 2);
    p->parts[L_THIGH].joints[1]->y = dst->y + (head_h * 6);

    p->parts[L_CALF].joints[0] = p->parts[L_THIGH].joints[1];
    p->parts[L_CALF].joints[1] = &p->joints[joint_idx++];
    p->parts[L_CALF].joints[1]->x = dst->x + CW - (head_w / 2);
    p->parts[L_CALF].joints[1]->y = dst->y + (head_h * 8);

    p->parts[R_THIGH].joints[0] = p->parts[TORSO].joints[1];
    p->parts[R_THIGH].joints[1] = &p->joints[joint_idx++];
    p->parts[R_THIGH].joints[1]->x = dst->x + CW + (head_w / 2);
    p->parts[R_THIGH].joints[1]->y = dst->y + (head_h * 6);
    
    p->parts[R_CALF].joints[0] = p->parts[R_THIGH].joints[1];
    p->parts[R_CALF].joints[1] = &p->joints[joint_idx++];
    p->parts[R_CALF].joints[1]->x = dst->x + CW + (head_w / 2);
    p->parts[R_CALF].joints[1]->y = dst->y + (head_h * 8);
}

void init_default_puppet(Puppet *p, const SDL_FRect *dst) {
    if (!p)
        return;
    if (p->parts)
        SDL_free(p->parts);
    p->nb_parts = DEFAULT_PUPPET_PARTS;
    p->nb_joints = 13;
    p->parts = SDL_malloc(sizeof(PuppetPart) * DEFAULT_PUPPET_PARTS);
    p->joints = SDL_malloc(sizeof(SDL_FPoint) * 13);
    init_default_proportions(p, dst); 
}

void clear_puppet(Puppet *p) {
    if (!p)
        return;
    SDL_free(p->joints);
    SDL_free(p->parts);
    p->joints = NULL;
    p->parts = NULL;
    p->nb_joints = 0;
    p->nb_parts = 0;
}

void render_puppet(SDL_Renderer *r, const Puppet *p) {
    SET_RENDER_COLOR_RGBA(r,RGBA_RED);
    SDL_FRect rect;
    for (Uint32 i = 0; i < p->nb_joints; i++) {
        rect.x = p->joints[i].x - 3;
        rect.y = p->joints[i].y - 3;
        rect.w = 7;
        rect.h = 7;
        SDL_RenderFillRect(r, &rect);
    }

    SET_RENDER_COLOR_RGBA(r, RGBA_GREEN);
    for (Uint32 i = 0; i < p->nb_parts; i++)
        SDL_RenderLine(r,
                       p->parts[i].joints[0]->x, p->parts[i].joints[0]->y,
                       p->parts[i].joints[1]->x, p->parts[i].joints[1]->y);
    
}





















