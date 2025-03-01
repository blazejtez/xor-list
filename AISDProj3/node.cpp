#include "node.h"
using namespace std;

Node *eval_next_adress(Node *curr, Node *prev) {
    return calc_xor(prev, curr->xor_adress);
}
Node *eval_prev_adress(Node *curr, Node *next) {
    return (Node *)((int)curr->xor_adress ^ (int)next);
}
Node *calc_xor(Node *prev, Node *next) {
    return (Node *)((int)prev ^ (int)next);
}
Node *initialize_node(int n, Node *prev, Node *next) {
    Node *new_node = new Node;
    new_node->value = n;
    new_node->xor_adress = calc_xor(prev, next);
    return new_node;
}
