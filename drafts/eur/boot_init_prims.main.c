/* Europe's boot_init_prims (boot.c), 2 of 298 words off: the three title
   sprites become 256/256/128 x 240 pages, each with its own texture-page
   packet (Title.mode[3]), set up in a loop like the fade pages. All that
   differs is the order of two preheader insns before the first loop:
   retail has "move s0,s1" (ti = sp) before "addiu s4,s1,60" (tp), this the
   other way round. Writing ti = sp first makes cse treat ti as the class
   head, so tp is computed from ti and the allocation changes (31 words).
   The rgb stores of d[0] go first to get the d[0].h store after them. */
void boot_init_prims(void) {
    int t[18];
    int j, i;
    SPRT *sp;
    SPRT *sb;
    DR_TPAGE *tp;
    TILE *dp;
    TILE *tile;
    Title *ti;

    *(Six *)&t[0] = *(Six *)boot_tpage_x_screen2;
    *(Six *)&t[6] = *(Six *)boot_tpage_x_title;
    *(Six *)&t[12] = *(Six *)boot_tpage_y;
    for (j = 0; j < 2; j++) {
        tile = &boot_black_tile[j];
        SetTile(tile);
        SetSemiTrans(tile, 1);
        boot_black_tile[j].tag.r0 = 0x10;
        boot_black_tile[j].tag.g0 = 0x10;
        boot_black_tile[j].tag.b0 = 0x10;
        tile->w = 0x280;
        tile->x0 = 0;
        tile->y0 = 0;
        tile->h = 0x1E0;
        SetDrawMode(&boot_black_mode[j], 1, 0, GetTPage(0, 2, 0x280, 0), 0);

        sp = &boot_prims[j].sprt[0];
        tp = (DR_TPAGE *)((char *)sp + 0x3C);
        ti = (Title *)sp;
        for (i = 0; i < 3; i++, sp++, tp++) {
            SetSprt(sp);
            sp->clut = GetClut(0, 0x1E0);
            SetDrawTPage(tp, 0, 0, GetTPage(0, 0, t[i], t[12 + i]));
        }
        ti->sprt[2].w = 0x80;
        ti->sprt[0].u0 = 0; ti->sprt[0].v0 = 0;
        ti->sprt[0].w = 0x100; ti->sprt[0].h = 0xF0;
        ti->sprt[0].x0 = 0; ti->sprt[0].y0 = 0;
        ti->sprt[1].u0 = 0; ti->sprt[1].v0 = 0;
        ti->sprt[1].w = 0x100; ti->sprt[1].h = 0xF0;
        ti->sprt[1].x0 = 0x100; ti->sprt[1].y0 = 0;
        ti->sprt[2].u0 = 0; ti->sprt[2].v0 = 0;
        ti->sprt[2].h = 0xF0; ti->sprt[2].x0 = 0x200; ti->sprt[2].y0 = 0;

        sb = ti->b;
        tp = ti->c;
        dp = ti->d;
        for (i = 0; i < 2; i++, sb++, tp++, dp++) {
            SetSprt(sb);
            sb->clut = GetClut(0, 0x1E0);
            SetDrawTPage(tp, 0, 0, GetTPage(0, 0, t[i], t[12 + i]));
            SetTile(dp);
        }
        ti->d[0].tag.r0 = 0;
        ti->d[0].tag.g0 = 0;
        ti->d[0].tag.b0 = 0;
        ti->d[0].x0 = 0x50;
        ti->d[0].y0 = 0x102;
        ti->d[0].w = 0x1E0;
        ti->d[0].h = 0x1E;
        ti->d[1].y0 = 0xFF;
        ti->d[1].h = 3;
        ti->b[0].u0 = 0;
        ti->b[0].v0 = 0;
        ti->b[0].w = 0x100;
        ti->b[0].h = 0x1E;
        ti->b[1].u0 = 0;
        ti->b[1].v0 = 0;
        ti->b[1].w = 0xE0;
        ti->b[1].h = 0x1E;
        sp = ti->fade;
        tp = ti->fmode;
        for (i = 0; i < 6; i++, sp++, tp++) {
            SetSprt(sp);
            sp->clut = GetClut(0, 0x1E0);
            SetDrawTPage(tp, 0, 0, GetTPage(1, 0, t[6 + i], t[12 + i]));
        }
        ti->fade[2].w = 0x80;
        ti->fade[2].x0 = 0x200;
        ti->fade[0].u0 = 0; ti->fade[0].v0 = 0;
        ti->fade[0].w = 0x100;
        ti->fade[0].h = 0x100;
        ti->fade[0].x0 = 0; ti->fade[0].y0 = 0;
        ti->fade[1].u0 = 0; ti->fade[1].v0 = 0;
        ti->fade[1].w = 0x100; ti->fade[1].h = 0x100;
        ti->fade[1].x0 = 0x100; ti->fade[1].y0 = 0;
        ti->fade[2].u0 = 0; ti->fade[2].v0 = 0;
        ti->fade[2].h = 0x100; ti->fade[2].y0 = 0;
        ti->fade[3].u0 = 0; ti->fade[3].v0 = 0;
        ti->fade[3].w = 0x100; ti->fade[3].h = 0xF0;
        ti->fade[3].x0 = 0; ti->fade[3].y0 = 0x100;
        ti->fade[4].u0 = 0; ti->fade[4].v0 = 0;
        ti->fade[4].w = 0x100; ti->fade[4].h = 0xF0;
        ti->fade[4].x0 = 0x100; ti->fade[4].y0 = 0x100;
        ti->fade[5].u0 = 0; ti->fade[5].v0 = 0;
        ti->fade[5].w = 0x80; ti->fade[5].h = 0xF0;
        ti->fade[5].x0 = 0x200; ti->fade[5].y0 = 0x100;
    }
}
