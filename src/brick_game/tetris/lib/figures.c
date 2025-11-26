#include "tetris.h"

#define ROTATE 4

// I figure
static const char i_1[SIZE_BLOCK][SIZE_BLOCK] = {
    {0, 0, 0, 0}, {0, 0, 0, 0}, {1, 1, 1, 1}, {0, 0, 0, 0}};
static const char i_2[SIZE_BLOCK][SIZE_BLOCK] = {
    {0, 0, 1, 0}, {0, 0, 1, 0}, {0, 0, 1, 0}, {0, 0, 1, 0}};

static const char *i_p_1[SIZE_BLOCK] = {i_1[0], i_1[1], i_1[2], i_1[3]};
static const char *i_p_2[SIZE_BLOCK] = {i_2[0], i_2[1], i_2[2], i_2[3]};

static const char **i_rotate[ROTATE] = {i_p_1, i_p_2, i_p_1, i_p_2};

// O figure
static const char o_1[SIZE_BLOCK][SIZE_BLOCK] = {
    {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 1, 1}, {0, 0, 1, 1}};

static const char *o_p_1[SIZE_BLOCK] = {o_1[0], o_1[1], o_1[2], o_1[3]};

static const char **o_rotate[ROTATE] = {o_p_1, o_p_1, o_p_1, o_p_1};

// s figure
static const char s_1[SIZE_BLOCK][SIZE_BLOCK] = {
    {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 1, 1}, {0, 1, 1, 0}};
static const char s_2[SIZE_BLOCK][SIZE_BLOCK] = {
    {0, 0, 0, 0}, {0, 0, 1, 0}, {0, 0, 1, 1}, {0, 0, 0, 1}};

static const char *s_p_1[SIZE_BLOCK] = {s_1[0], s_1[1], s_1[2], s_1[3]};
static const char *s_p_2[SIZE_BLOCK] = {s_2[0], s_2[1], s_2[2], s_2[3]};

static const char **s_rotate[ROTATE] = {s_p_1, s_p_2, s_p_1, s_p_2};

// z figure
static const char z_1[SIZE_BLOCK][SIZE_BLOCK] = {
    {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 1, 1, 0}, {0, 0, 1, 1}};
static const char z_2[SIZE_BLOCK][SIZE_BLOCK] = {
    {0, 0, 0, 0}, {0, 0, 0, 1}, {0, 0, 1, 1}, {0, 0, 1, 0}};

static const char *z_p_1[SIZE_BLOCK] = {z_1[0], z_1[1], z_1[2], z_1[3]};
static const char *z_p_2[SIZE_BLOCK] = {z_2[0], z_2[1], z_2[2], z_2[3]};

static const char **z_rotate[ROTATE] = {z_p_1, z_p_2, z_p_1, z_p_2};

// t figure
static const char t_1[SIZE_BLOCK][SIZE_BLOCK] = {
    {0, 0, 0, 0}, {0, 0, 1, 0}, {0, 1, 1, 1}, {0, 0, 0, 0}};
static const char t_2[SIZE_BLOCK][SIZE_BLOCK] = {
    {0, 0, 0, 0}, {0, 0, 1, 0}, {0, 0, 1, 1}, {0, 0, 1, 0}};
static const char t_3[SIZE_BLOCK][SIZE_BLOCK] = {
    {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 1, 1, 1}, {0, 0, 1, 0}};
static const char t_4[SIZE_BLOCK][SIZE_BLOCK] = {
    {0, 0, 0, 0}, {0, 0, 1, 0}, {0, 1, 1, 0}, {0, 0, 1, 0}};

static const char *t_p_1[SIZE_BLOCK] = {t_1[0], t_1[1], t_1[2], t_1[3]};
static const char *t_p_2[SIZE_BLOCK] = {t_2[0], t_2[1], t_2[2], t_2[3]};
static const char *t_p_3[SIZE_BLOCK] = {t_3[0], t_3[1], t_3[2], t_3[3]};
static const char *t_p_4[SIZE_BLOCK] = {t_4[0], t_4[1], t_4[2], t_4[3]};

static const char **t_rotate[ROTATE] = {t_p_1, t_p_2, t_p_3, t_p_4};

// L figure
static const char L_1[SIZE_BLOCK][SIZE_BLOCK] = {
    {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 1}, {0, 1, 1, 1}};
static const char L_2[SIZE_BLOCK][SIZE_BLOCK] = {
    {0, 0, 0, 0}, {0, 0, 1, 0}, {0, 0, 1, 0}, {0, 0, 1, 1}};
static const char L_3[SIZE_BLOCK][SIZE_BLOCK] = {
    {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 1, 1, 1}, {0, 1, 0, 0}};
static const char L_4[SIZE_BLOCK][SIZE_BLOCK] = {
    {0, 0, 0, 0}, {0, 0, 1, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}};

static const char *L_p_1[SIZE_BLOCK] = {L_1[0], L_1[1], L_1[2], L_1[3]};
static const char *L_p_2[SIZE_BLOCK] = {L_2[0], L_2[1], L_2[2], L_2[3]};
static const char *L_p_3[SIZE_BLOCK] = {L_3[0], L_3[1], L_3[2], L_3[3]};
static const char *L_p_4[SIZE_BLOCK] = {L_4[0], L_4[1], L_4[2], L_4[3]};

static const char **L_rotate[ROTATE] = {L_p_1, L_p_2, L_p_3, L_p_4};

// J figure
static const char J_1[SIZE_BLOCK][SIZE_BLOCK] = {
    {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 1, 0, 0}, {0, 1, 1, 1}};
static const char J_2[SIZE_BLOCK][SIZE_BLOCK] = {
    {0, 0, 0, 0}, {0, 0, 1, 1}, {0, 0, 1, 0}, {0, 0, 1, 0}};
static const char J_3[SIZE_BLOCK][SIZE_BLOCK] = {
    {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 1, 1, 1}, {0, 0, 0, 1}};
static const char J_4[SIZE_BLOCK][SIZE_BLOCK] = {
    {0, 0, 0, 0}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 1, 1}};

static const char *J_p_1[SIZE_BLOCK] = {J_1[0], J_1[1], J_1[2], J_1[3]};
static const char *J_p_2[SIZE_BLOCK] = {J_2[0], J_2[1], J_2[2], J_2[3]};
static const char *J_p_3[SIZE_BLOCK] = {J_3[0], J_3[1], J_3[2], J_3[3]};
static const char *J_p_4[SIZE_BLOCK] = {J_4[0], J_4[1], J_4[2], J_4[3]};

static const char **J_rotate[ROTATE] = {J_p_1, J_p_2, J_p_3, J_p_4};

/**
 * @brief Возврашает фигуру согасно заданным параметрам.
 * @param f Тип фигуры
 * @param r Вариант пространственной ориентации фигуры
 * @return Матрица c фигурой
 */
const char **get_figure(Figure f, Rotate_num r) {
  const char **result = NULL;

  switch (f) {
    case I_figure:
      result = i_rotate[r];
      break;
    case O_figure:
      result = o_rotate[r];
      break;
    case S_figure:
      result = s_rotate[r];
      break;
    case Z_figure:
      result = z_rotate[r];
      break;
    case T_figure:
      result = t_rotate[r];
      break;
    case L_figure:
      result = L_rotate[r];
      break;
    case J_figure:
      result = J_rotate[r];
      break;
  }

  return result;
}
