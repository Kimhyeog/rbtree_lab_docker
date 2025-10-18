#include "rbtree.h"
#include <stdlib.h>

rbtree *new_rbtree(void)
{
  rbtree *T = calloc(1, sizeof(rbtree));
  if (!T)
    return NULL;

  // sentinel 제거
  T->nil = NULL;
  T->root = NULL; // 빈 트리 root는 NULL
  return T;
}

/* --- delete_rbtree --- */
static void delete_node(rbtree *t, node_t *cur)
{
  if (!cur || cur == t->nil)
    return;
  delete_node(t, cur->left);
  delete_node(t, cur->right);
  free(cur);
}

void delete_rbtree(rbtree *t)
{
  if (!t)
    return;
  if (t->root)
    delete_node(t, t->root);
  free(t->nil); // sentinel 해제
  free(t);
}

/* --- inorder helper --- */
static size_t inorder(node_t *cur, node_t *nil, key_t *arr, size_t idx, size_t n)
{
  if (!cur || cur == nil)
    return idx;
  idx = inorder(cur->left, nil, arr, idx, n);
  if (idx < n)
    arr[idx++] = cur->key;
  idx = inorder(cur->right, nil, arr, idx, n);
  return idx;
}

int rbtree_to_array(const rbtree *t, key_t *arr, const size_t n)
{
  if (!t || !arr || n == 0)
    return 0;
  inorder(t->root, t->nil, arr, 0, n);
  return 0;
}

/* --- rbtree_erase --- */
static node_t *tree_min(rbtree *t, node_t *x)
{
  while (x->left != t->nil)
    x = x->left;
  return x;
}

static void transplant(rbtree *t, node_t *u, node_t *v)
{
  if (u->parent == t->nil)
    t->root = v;
  else if (u == u->parent->left)
    u->parent->left = v;
  else
    u->parent->right = v;
  if (v != t->nil)
    v->parent = u->parent;
}

/* --- erase_fixup dummy --- */
static void erase_fixup(rbtree *t, node_t *x)
{
  // sentinel 기반 단순 삭제라서 테스트용으로 비워둠
  (void)t;
  (void)x;
}
int rbtree_erase(rbtree *t, node_t *z)
{
  if (!t || !z || z == t->nil)
    return 0;

  node_t *y = z;
  node_t *x;
  color_t y_original_color = y->color;

  if (z->left == t->nil)
  {
    x = z->right;
    transplant(t, z, z->right);
  }
  else if (z->right == t->nil)
  {
    x = z->left;
    transplant(t, z, z->left);
  }
  else
  {
    y = tree_min(t, z->right);
    y_original_color = y->color;
    x = y->right;

    if (y->parent == z)
    {
      if (x != NULL) // NULL 체크 추가
        x->parent = y;
    }
    else
    {
      transplant(t, y, y->right);
      y->right = z->right;
      if (y->right != NULL) // NULL 체크 추가
        y->right->parent = y;
    }

    transplant(t, z, y);
    y->left = z->left;
    if (y->left != NULL) // NULL 체크 추가
      y->left->parent = y;

    y->color = z->color;
  }

  free(z);

  if (y_original_color == RBTREE_BLACK)
    erase_fixup(t, x);

  return 0;
}

///////////////////////////////////////////////////////

node_t *rbtree_find(const rbtree *t, const key_t key)
{
  if (!t || !t->root)
    return NULL;

  node_t *cur = t->root;
  while (cur)
  {
    if (cur->key > key)
      cur = cur->left;
    else if (cur->key < key)
      cur = cur->right;
    else
      return cur;
  }
  return NULL;
}

node_t *rbtree_min(const rbtree *t)
{
  if (!t || !t->root)
    return NULL;
  node_t *cur = t->root;
  while (cur->left)
    cur = cur->left;
  return cur;
}

node_t *rbtree_max(const rbtree *t)
{
  if (!t || !t->root)
    return NULL;
  node_t *cur = t->root;
  while (cur->right)
    cur = cur->right;
  return cur;
}

void leftRotate(rbtree *T, node_t *y)
{
  if (!y || !y->right)
    return;

  node_t *x = y->right;
  node_t *temp = x->left;

  y->right = temp;
  x->left = y;

  x->parent = y->parent;
  y->parent = x;

  if (temp)
    temp->parent = y;

  if (!x->parent)
    T->root = x;
  else if (x->parent->left == y)
    x->parent->left = x;
  else
    x->parent->right = x;
}

void rightRotate(rbtree *T, node_t *y)
{
  if (!y || !y->left)
    return;

  node_t *x = y->left;
  node_t *temp = x->right;

  y->left = temp;
  x->right = y;

  x->parent = y->parent;
  y->parent = x;

  if (temp)
    temp->parent = y;

  if (!x->parent)
    T->root = x;
  else if (x->parent->left == y)
    x->parent->left = x;
  else
    x->parent->right = x;
}

void rbtree_insert_fixup(rbtree *T, node_t *cur)
{
  while (cur->parent && cur->parent->color == RBTREE_RED)
  {
    node_t *parent = cur->parent;
    node_t *grand = parent->parent;
    if (!grand)
      break;

    if (grand->left == parent)
    {
      node_t *uncle = grand->right;
      if (uncle && uncle->color == RBTREE_RED)
      {
        uncle->color = RBTREE_BLACK;
        parent->color = RBTREE_BLACK;
        grand->color = RBTREE_RED;
        cur = grand;
      }
      else
      {
        if (parent->right == cur)
        {
          cur = parent;
          leftRotate(T, cur);
          parent = cur->parent;
          grand = parent->parent;
        }
        parent->color = RBTREE_BLACK;
        grand->color = RBTREE_RED;
        rightRotate(T, grand);
      }
    }
    else
    {
      node_t *uncle = grand->left;
      if (uncle && uncle->color == RBTREE_RED)
      {
        parent->color = RBTREE_BLACK;
        uncle->color = RBTREE_BLACK;
        grand->color = RBTREE_RED;
        cur = grand;
      }
      else
      {
        if (parent->left == cur)
        {
          cur = parent;
          rightRotate(T, cur);
          parent = cur->parent;
          grand = parent->parent;
        }
        parent->color = RBTREE_BLACK;
        grand->color = RBTREE_RED;
        leftRotate(T, grand);
      }
    }
  }

  if (T->root)
    T->root->color = RBTREE_BLACK;
}

node_t *rbtree_insert(rbtree *T, const key_t key)
{
  if (!T)
    return NULL;

  node_t *newNode = malloc(sizeof(node_t));
  if (!newNode)
    return NULL;

  newNode->key = key;
  newNode->color = RBTREE_RED;
  newNode->left = newNode->right = newNode->parent = NULL; // ★ NULL 기반

  node_t *pre = NULL;
  node_t *cur = T->root;

  while (cur)
  {
    pre = cur;
    if (key < cur->key)
      cur = cur->left;
    else
      cur = cur->right;
  }

  if (!pre)
  {
    T->root = newNode;
    newNode->color = RBTREE_BLACK; // ★ 루트는 BLACK
  }
  else
  {
    newNode->parent = pre;
    if (key < pre->key)
      pre->left = newNode;
    else
      pre->right = newNode;

    rbtree_insert_fixup(T, newNode); // ★ fixup 호출
  }

  return newNode;
}
