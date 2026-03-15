#ifndef XORLIST_H
#define XORLIST_H
#include "node.h"

struct XorList {
        Node *beg;
        Node *prev;
        Node *curr;
        Node *end;
};

XorList *initialize_list();

void actual(XorList *xor_list);
void next(XorList *xor_list);
void prev(XorList *xor_list);
void add_beg(XorList *xor_list, int n);
void add_end(XorList *xor_list, int n);
void add_act(XorList *xor_list, int n);
void del_beg(XorList *xor_list);
void del_end(XorList *xor_list);
void del(XorList **xor_list, Node *to_delete, Node **prev_node);
void del_val(XorList *xor_list, int n);
void del_act(XorList *xor_list);
void print_forward(XorList *xor_list);
void print_backward(XorList *xor_list);
void delete_all(XorList *xor_list);
#endif
