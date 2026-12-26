/* The models of a field: reading their files and putting them together in memory. */
#include "ff7.h"
#include "field_models.h"

/* The file of a field's models, and of one model. */
typedef struct {
    u32 size;
    s32 body_at;                /* 0x04 */
} ModelFile;

typedef struct {
    s16 x, y, z;
    s8 first;                   /* the place of what comes with it, among the model's own */
    u8 unk07;
    u8 r, g, b;
    u8 count;
} ModelLight;

/* What a field changes on one model: scale, lights, and data of its own. The counts of the three lights belong
 * to its bones, its parts and its animations. 0x30 bytes. */
typedef struct {
    u16 unk00;
    u16 scale;                  /* 0x02 */
    s32 data_at;                /* 0x04 */
    u8 r, g, b, unk0B;          /* 0x08 */
    ModelLight lights[3];       /* 0x0C */
} ModelLook;

typedef struct {
    u32 unk00;
    u32 count;                  /* 0x04 */
    s32 textures_at;            /* 0x08 */
    s32 looks_at;               /* 0x0C */
    ModelLook looks[1];         /* 0x10 */
} ModelBody;

typedef struct { s16 w, h, x, y; s32 data_at; } TextureEntry;

/* Pictures of models. more is the place of a second list, in two pieces. */
typedef struct {
    u32 unk00;
    u8 count;                   /* 0x04 */
    u8 more_high;               /* 0x05 */
    u16 more_low;               /* 0x06 */
    TextureEntry entries[1];    /* 0x08 */
} Textures;

typedef struct {
    u32 kind;                   /* 0x00 */
    s32 data_at;                /* 0x04 */
    s32 size;                   /* 0x08 */
    union { u32 number; void *to; RECT rect; } where;   /* 0x0C */
} PictureEntry;

typedef struct { s32 count; s32 unk04; PictureEntry entries[1]; } PictureList;

typedef struct { u8 b[0x200]; } Picture;
typedef struct { u8 b[0x20]; } Palette;

extern ModelList *model_list;
extern ModelSet *model_set;
extern ModelPictures *model_pictures;
extern u8 *free_memory;
extern u8 *model_file_place;
extern ModelLook *water_rings;
extern s32 field_files[];
extern s16 field_number;
extern DiscFile character_files[];
extern DiscFile model_pictures_file[];
extern u8 model_buffer[];

void DiscReadPacked(s32 sector, s32 size, void *to, s32 done);
s32 DiscStep(void);
void memcpy(void *to, void *from, s32 size);
void DrawSync(s32 mode);                       /* DrawSync */
void LoadImage(RECT *rect, void *data);         /* LoadImage */
void ModelPose(Model *model, MATRIX *root, s32 animation, s32 frame);
u8 *ModelMemoryGive(Model *model, u8 *to, s32 number);
void ModelEffectsClear(void);
void ModelTint(Model *model, u8 *how);
void ModelFaceSet(Model *model, u8 *how);
void ModelLightForGood(Model *model, u8 *lights);
ModelLook *ModelFileInstall(ModelList *list, ModelSet *set, char *name, void *to);
void ModelTexturesSend(Textures *textures);
void ModelPicturesReplace(u8 *list);
u8 *ModelSetMake(ModelList *list, u8 *room);
u8 *CharacterFilesLoad(ModelList *list, ModelSet *set, u8 *to, s32 with_pictures);
u8 *CharacterFileLoad(ModelList *list, ModelSet *set, u8 *to, s32 number);

/*
 * @routine field 800AA930 FieldModelsLoad
 * WHAT IT DOES: Reads and builds all the models of the field.
 * HOW: Makes the set from the field's list, reads the field's model file to 801B0000, the files of the main
 *      characters behind the set and the shared pictures to 80128000, then puts all together. Only the first
 *      model is left on, and every model's eyes are set open.
 * Entry: the globals of the field that is loaded. Exit: free_memory, where the free memory begins.
 */
void FieldModelsLoad(void)
{
    u32 i;

    model_pictures = (ModelPictures *)0x80128000;
    free_memory = ModelSetMake(model_list, (u8 *)model_set);
    model_file_place = free_memory;
    DiscReadPacked(field_files[field_number * 6], field_files[field_number * 6 + 1], (void *)0x801B0000, 0);
    while (DiscStep() != 0) {
    }
    FAST_POINTERS[0] = character_files;
    FAST_POINTERS[1] = model_pictures_file;
    free_memory = CharacterFilesLoad(model_list, model_set, free_memory, 1);
    free_memory = (u8 *)ModelFileInstall(model_list, model_set, "", (void *)0x801B0000);
    for (i = 1; i < model_set->count; i++) {
        model_set->models[i].on = 0;
    }
    for (i = 0; i < model_set->count; i++) {
        u8 *fast = FAST_RAM;

        fast[0] = 1;
        fast[1] = 1;
        fast[2] = 0;
        fast[3] = i;
        ModelFaceSet(&model_set->models[i], fast);
    }
    ModelEffectsClear();
}

/*
 * @routine field 800AC35C ModelFileInstall
 * WHAT IT DOES: Puts the field's own parts on its models and makes everything they need to be drawn.
 * HOW: Reads the file first when a name is given, else moves the one in memory behind the models. Sends its
 *      pictures to video memory, copies its bones, parts and animations into each model with their addresses made
 *      whole, then for every model builds the packets, loads its palette, and sets eyes, lights and colours in both
 *      buffers. The looks are moved to the file's front, over what is used up.
 * Entry: the field's model list, the set, a file name or "", where the file is or goes; the first word of fast RAM
 *        names the file on the disc. Exit: the looks, from where the memory is still used; water_rings the same.
 */
ModelLook *ModelFileInstall(ModelList *list, ModelSet *set, char *name, void *to)
{
    ModelEntry *entries = list->entries;
    u8 *fast = FAST_RAM;
    DiscFile *disc = *(DiscFile **)fast;
    MATRIX unit;
    RECT rect;
    s32 *file = to;
    s32 *from, *copy;
    ModelBody *body;
    Textures *textures;
    ModelLook *look, *looks, *given;
    Model *model;
    ModelPart *part;
    Animation *animation;
    u8 *end;
    s32 base;
    u32 i, j, n, count, number;

    if (*name != 0) {
        DiscReadPacked(disc->sector, disc->size, file, 0);
        while (DiscStep() != 0) {
        }
    } else {
        s32 *old = file;
        s32 *moved = (s32 *)model_file_place;
        s32 words, blocks, k;

        words = *(u32 *)file / 4 + (*(u32 *)file % 4 != 0);
        blocks = words / 4;
        for (k = 0; k < blocks; k++) {
            moved[0] = old[0];
            moved[1] = old[1];
            moved[2] = old[2];
            moved[3] = old[3];
            moved += 4;
            old += 4;
        }
        for (k = blocks * 4; k < words; k++) {
            *moved++ = *old++;
        }
        file = (s32 *)model_file_place;
    }
    body = (ModelBody *)((u8 *)file + ((ModelFile *)file)->body_at);
    textures = (Textures *)((u8 *)body + body->textures_at);
    if (*(u32 *)&textures->count & 0xFFFFFF00) {
        ModelPicturesReplace((u8 *)textures + (textures->more_high << 16 | textures->more_low));
    }
    ModelTexturesSend(textures);
    DrawSync(0);
    base = (s32)file - 0x80000000;
    count = body->count;
    for (i = 0; i < count; i++) {
        if (entries[i].on != 0) {
            look = &body->looks[i];
            model = &set->models[entries[i].model];
            model->scale = look->scale;
            from = (s32 *)((u8 *)look + look->data_at);
            n = look->lights[0].count;
            copy = (s32 *)model->data;
            for (j = 0; j < n; j++) {
                copy[look->lights[0].first + j] = *from++;
            }
            part = (ModelPart *)(model->data + model->parts_at);
            n = look->lights[1].count;
            for (j = 0; j < n; j++) {
                COPY_8(&part[look->lights[1].first + j], from);
                part[look->lights[1].first + j].data = (u8 *)(base + (s32)((ModelPart *)from)->data);
                from += sizeof(ModelPart) / 4;
            }
            animation = (Animation *)(model->data + model->animations_at);
            n = look->lights[2].count;
            for (j = 0; j < n; j++) {
                COPY_4(&animation[look->lights[2].first + j], from);
                animation[look->lights[2].first + j].data = (u8 *)(base + (s32)((Animation *)from)->data);
                from += sizeof(Animation) / 4;
            }
        }
    }
    looks = (ModelLook *)((u8 *)body + body->looks_at);
    given = body->looks;
    for (i = 0; i < count; i++) {
        COPY_12(&looks[i], &given[i]);
    }
    end = (u8 *)body;
    for (i = 0; i < count; i++) {
        if (entries[i].on == 0)
            continue;                   /* with braces the compiler would keep a pointer for the entries */
        number = entries[i].model;
        end = ModelMemoryGive(&set->models[number], end, number);
        if (set->models[number].palette < 33) {
            rect.x = 320;
            rect.y = number + 480;
            rect.w = 16;
            rect.h = 1;
            LoadImage(&rect, (u8 *)model_pictures + model_pictures->palettes_at + set->models[number].palette * 32);
            fast[0] = 0;
            fast[1] = 0;
            fast[2] = 0;
            fast[3] = number;
            ModelFaceSet(&set->models[number], fast);
        }
        SET_DIAGONAL(&unit, 4096);
        FAST_WORD = 1;
        ModelPose(&set->models[number], &unit, 0, 0);
        fast[0] = looks[i].r;
        fast[1] = looks[i].g;
        fast[2] = looks[i].b;
        fast[3] = looks[i].lights[0].r;
        fast[4] = looks[i].lights[0].g;
        fast[5] = looks[i].lights[0].b;
        fast[12] = looks[i].lights[0].x;
        fast[13] = (u16)looks[i].lights[0].x >> 8;
        fast[14] = looks[i].lights[0].y;
        fast[15] = (u16)looks[i].lights[0].y >> 8;
        fast[16] = looks[i].lights[0].z;
        fast[17] = (u16)looks[i].lights[0].z >> 8;
        fast[6] = looks[i].lights[1].r;
        fast[7] = looks[i].lights[1].g;
        fast[8] = looks[i].lights[1].b;
        fast[18] = looks[i].lights[1].x;
        fast[19] = (u16)looks[i].lights[1].x >> 8;
        fast[20] = looks[i].lights[1].y;
        fast[21] = (u16)looks[i].lights[1].y >> 8;
        fast[22] = looks[i].lights[1].z;
        fast[23] = (u16)looks[i].lights[1].z >> 8;
        fast[9] = looks[i].lights[2].r;
        fast[10] = looks[i].lights[2].g;
        fast[11] = looks[i].lights[2].b;
        fast[24] = looks[i].lights[2].x;
        fast[25] = (u16)looks[i].lights[2].x >> 8;
        fast[26] = looks[i].lights[2].y;
        fast[27] = (u16)looks[i].lights[2].y >> 8;
        fast[28] = looks[i].lights[2].z;
        fast[29] = (u16)looks[i].lights[2].z >> 8;
        fast[30] = 0;
        ModelLightForGood(&set->models[number], fast);
        fast[0] = 0;
        fast[1] = 0;
        fast[2] = 0;
        fast[3] = 0;
        fast[4] = 0;
        fast[5] = 0;
        fast[6] = 1;
        ModelTint(&set->models[number], fast);
        fast[0] = 0;
        fast[1] = 0;
        fast[2] = 0;
        fast[3] = 0;
        fast[4] = 0;
        fast[5] = 0;
        fast[6] = 1;
        model_buffer[0] ^= 1;
        ModelTint(&set->models[number], fast);
        model_buffer[0] ^= 1;
    }
    water_rings = looks;
    return looks;
}

/*
 * @routine field 800AD7B8 ModelTexturesSend
 * WHAT IT DOES: Sends the pictures of a model file to video memory.
 * HOW: Each entry has its place and size, and the place of its data in the file.
 * Entry: the file's picture part. Exit: nothing.
 */
void ModelTexturesSend(Textures *textures)
{
    TextureEntry *entries = textures->entries;
    RECT rect;
    u32 count = textures->count;
    u32 i;

    for (i = 0; i < count; i++) {
        rect.x = entries[i].x;
        rect.y = entries[i].y;
        rect.w = entries[i].w;
        rect.h = entries[i].h;
        LoadImage(&rect, (u8 *)textures + entries[i].data_at);
    }
}

/*
 * @routine field 800AD858 ModelPicturesReplace
 * WHAT IT DOES: Puts the extra pictures and palettes of a model file where they belong.
 * HOW: Kind 0 is copied to an address, 1 replaces one of the shared eye pictures, 2 one of the shared palettes,
 *      3 goes to video memory. Numbers beyond the shared ones are left out.
 * Entry: the list, or null. Exit: nothing.
 */
void ModelPicturesReplace(u8 *list)
{
    PictureEntry *entries;
    s32 count;
    s32 i;

    if (list == NULL) {
        return;
    }
    count = ((PictureList *)list)->count;
    if (count != 0) {
        entries = ((PictureList *)list)->entries;
        for (i = 0; i < count; i++) {
            switch (entries[i].kind) {
            case 0:
                memcpy(entries[i].where.to, list + entries[i].data_at, entries[i].size);
                break;
            case 1:
                if (entries[i].where.number < model_pictures->picture_count) {
                    Picture *picture = (Picture *)((u8 *)model_pictures + model_pictures->pictures_at) + entries[i].where.number;

                    *picture = *(Picture *)(list + entries[i].data_at);
                }
                break;
            case 2:
                if (entries[i].where.number < model_pictures->palette_count) {
                    Palette *palette = (Palette *)((u8 *)model_pictures + model_pictures->palettes_at) + entries[i].where.number;

                    *palette = *(Palette *)(list + entries[i].data_at);
                }
                break;
            case 3:
                LoadImage(&entries[i].where.rect, list + entries[i].data_at);
                break;
            }
        }
    }
}

/*
 * @routine field 800ADAA4 ModelSetMake
 * WHAT IT DOES: Makes an empty set of models from the field's list.
 * HOW: Counts the ones that are on and gives each its number. Behind the records every model gets room for its
 *      bones, parts and animations. A main character has at least three animations.
 * Entry: the list, the memory for the set. Exit: the end of what it took.
 */
u8 *ModelSetMake(ModelList *list, u8 *room)
{
    ModelEntry *entry;
    Model *model;
    u32 i = 0;
    ModelSet *set = (ModelSet *)room;
    ModelEntry *entries = list->entries;

    s32 id, at;
    set->count = 0;
    for (; i < list->count; i++) {
        if (entries[i].on != 0) {
            entries[i].model = set->count;
            set->count++;
        } else {
            entries[i].model = 255;
        }
    }
    set->clearedShort = 0;
    set->clearedByte = 0;
    set->models = (Model *)(set + 1);
    set->clearedWord = 0;
    room += set->count * sizeof(Model) + sizeof(ModelSet);
    for (i = 0; i < list->count; i++) {
        entry = &entries[i];
        if (entry->on != 0) {
            id = entry->id;
            if (id > 0 && id < 10 && entry->animations < 3) {
                entry->animations = 3;
            }
            model = &set->models[entry->model];
            model->on = 1;
            model->effect = -1;
            model->bones = entry->bones;
            model->parts = entry->parts;
            model->animations = entry->animations;
            model->angle_x = model->angle_y = model->angle_z = 0;
            model->x = model->y = model->z = 0;
            model->id = entry->id;
            model->palette = entry->palette;
            model->scale = 4096;
            at = entry->bones * 4;
            model->parts_at = at;
            model->animations_at = at + entry->parts * 32;
            model->data = room;
            model->matrices = NULL;
            room += entry->bones * 4 + entry->parts * 32 + entry->animations * 16;
        }
    }
    model_file_place = NULL;
    return room;
}

/*
 * @routine field 800ADC90 CharacterFilesLoad
 * WHAT IT DOES: Reads the files of all the main characters in a field.
 * HOW: Goes through the list; the last file read may be asked for along with the shared eye pictures.
 * Entry: the list, the set, where the files go, whether the pictures are wanted; fast RAM holds the addresses of
 *        the two tables of files. Exit: the end of the last file's data.
 */
u8 *CharacterFilesLoad(ModelList *list, ModelSet *set, u8 *to, s32 with_pictures)
{
    DiscFile *files = FAST_POINTERS[0];
    DiscFile *pictures = FAST_POINTERS[1];
    u32 i;

    for (i = 0; i < list->count; i++) {
        FAST_POINTERS[0] = files;
        to = CharacterFileLoad(list, set, to, i);
    }
    if (with_pictures != 0) {
        DiscReadPacked(pictures->sector, pictures->size, model_pictures, 0);
        while (DiscStep() != 0) {
        }
    }
    return to;
}

/*
 * @routine field 800ADD70 CharacterFileLoad
 * WHAT IT DOES: Gives one main character its bones, parts and animations.
 * HOW: Reads the character's file, waits for it, makes its addresses whole and copies the tables into the model.
 *      When the same character stands earlier in the list, that model's tables are copied and nothing is read.
 * Entry: the list, the set, where the file goes, the number in the list; fast RAM holds the address of the table of
 *        files. Exit: where the next file can go; model_file_place the same.
 */
u8 *CharacterFileLoad(ModelList *list, ModelSet *set, u8 *to, s32 number)
{
    DiscFile *files = FAST_POINTERS[0];
    ModelEntry *entries = list->entries;
    Model *source, *model;
    s32 *bone, *bone_from;
    ModelPart *part, *part_from;
    Animation *animation, *animation_from;
    s32 id;
    u32 j;

    if (entries[number].on != 0) {
        id = (s8)entries[number].id;
        if (id > 0 && id < 10) {
            if (entries[number].loaded == 0) {
                u32 i, count;
                s32 base;

                switch (id) {
                case 1:
                    DiscReadPacked(files[0].sector, files[0].size, to, 0);
                    break;
                case 2:
                    DiscReadPacked(files[1].sector, files[1].size, to, 0);
                    break;
                case 3:
                    DiscReadPacked(files[2].sector, files[2].size, to, 0);
                    break;
                case 4:
                    DiscReadPacked(files[3].sector, files[3].size, to, 0);
                    break;
                case 5:
                    DiscReadPacked(files[4].sector, files[4].size, to, 0);
                    break;
                case 6:
                    DiscReadPacked(files[5].sector, files[5].size, to, 0);
                    break;
                case 7:
                    DiscReadPacked(files[6].sector, files[6].size, to, 0);
                    break;
                case 8:
                    DiscReadPacked(files[7].sector, files[7].size, to, 0);
                    break;
                case 9:
                    DiscReadPacked(files[8].sector, files[8].size, to, 0);
                    break;
                }
                while (DiscStep() != 0) {
                }
                for (i = 0; i < list->count; i++) {
                    if ((s8)entries[i].id == id) {
                        entries[i].loaded = 1;
                    }
                }
                model = &set->models[entries[number].model];
                source = (Model *)(to + ((ModelFile *)to)->body_at);
                base = (s32)to - 0x80000000;
                source->data = (u8 *)(base + (s32)source->data);
                bone = (s32 *)model->data;
                bone_from = (s32 *)source->data;
                count = source->bones;
                for (i = 0; i < count; i++) {
                    bone[i] = bone_from[i];
                }
                part = (ModelPart *)(model->data + model->parts_at);
                part_from = (ModelPart *)(source->data + source->parts_at);
                count = source->parts;
                for (i = 0; i < count; i++) {
                    COPY_8(&part[i], &part_from[i]);
                    part[i].data = (u8 *)(base + (s32)part_from[i].data);
                }
                animation = (Animation *)(model->data + model->animations_at);
                animation_from = (Animation *)(source->data + source->animations_at);
                count = source->animations;
                for (i = 0; i < count; i++) {
                    COPY_4(&animation[i], &animation_from[i]);
                    animation[i].data = (u8 *)(base + (s32)animation_from[i].data);
                }
                model_file_place = (u8 *)source;
                return (u8 *)source;
            }
            for (j = 0; j < number; j++) {
                if ((s8)entries[j].id == id) {
                    u32 i, count;

                    model = &set->models[entries[number].model];
                    source = &set->models[j];
                    bone = (s32 *)model->data;
                    bone_from = (s32 *)source->data;
                    count = source->bones;
                    for (i = 0; i < count; i++) {
                        bone[i] = bone_from[i];
                    }
                    part = (ModelPart *)(model->data + model->parts_at);
                    part_from = (ModelPart *)(source->data + source->parts_at);
                    count = source->parts;
                    for (i = 0; i < count; i++) {
                        COPY_8(&part[i], &part_from[i]);
                    }
                    animation = (Animation *)(model->data + model->animations_at);
                    animation_from = (Animation *)(source->data + source->animations_at);
                    count = source->animations;
                    for (i = 0; i < count; i++) {
                        COPY_4(&animation[i], &animation_from[i]);
                    }
                    break;
                }
            }
            model_file_place = to;
        }
    }
    return to;
}
