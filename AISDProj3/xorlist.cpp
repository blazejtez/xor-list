#include "xorlist.h"
#include "node.h"
#include <iostream>

bool is_empty(XorList *xor_list) {
    return xor_list->beg == nullptr && xor_list->end == nullptr &&
           xor_list->curr == nullptr;
}
bool has_one_element(XorList *xor_list) {
    return xor_list->beg == xor_list->end;
}
bool has_two_elements(XorList *xor_list) {
    return xor_list->beg->xor_adress == nullptr;
}

// utils
// dodaje wezel pomiedzy sasiadami w liscie, pod warunkiem ze nie sa to
// szczegolne przypadki tj xor_list ma wiecej niz jeden element. Radzi sobie z
// dwuelementowymi xor_listami
Node *add_reg(XorList **xor_list, Node **right_neighbour, Node **left_neighbour,
              int n) {
    if (has_two_elements(*xor_list)) {
        Node *nowy = initialize_node(n, *right_neighbour, *left_neighbour);
        // uaktualnienie xorow:
        (*left_neighbour)->xor_adress = calc_xor(nowy, *right_neighbour);
        (*right_neighbour)->xor_adress = calc_xor(nowy, *left_neighbour);
        // uaktualnienie listy musi sie odbyc w dedykowanych funkcjach.
        return nowy;
    } else {
        Node *nowy = initialize_node(n, *right_neighbour, *left_neighbour);
        Node *next_after_right_neighbour =
            eval_next_adress(*right_neighbour, *left_neighbour);
        Node *prev_than_left_neighbour =
            eval_prev_adress(*left_neighbour, *right_neighbour);
        // uaktualnienie xorow
        (*left_neighbour)->xor_adress =
            calc_xor(nowy, prev_than_left_neighbour);
        (*right_neighbour)->xor_adress =
            calc_xor(nowy, next_after_right_neighbour);
        // uaktualnienie listy musi sie odbyc w dedykowanych funkcjach.
        return nowy;
    }
}
void del(XorList **xor_list, Node *to_delete, Node **prev_node) {
    if (has_two_elements(*xor_list)) {
        if (to_delete == (*xor_list)->beg) {
            (*xor_list)->end->xor_adress = nullptr;
            (*xor_list)->curr = (*xor_list)->end;
        } else {
            (*xor_list)->beg->xor_adress = nullptr;
            (*xor_list)->curr = (*xor_list)->beg;
            (*xor_list)->end = (*xor_list)->beg;
        }
        delete to_delete;
        (*xor_list)->prev = nullptr;
        return;
    } else {
        Node *next = eval_next_adress(to_delete, *prev_node);
        Node *before_prev = eval_prev_adress(*prev_node, to_delete);
        // sasiedzi do zmiany
        Node *after_next = eval_next_adress(next, to_delete);
        next->xor_adress = calc_xor(*prev_node, after_next);
        (*prev_node)->xor_adress = calc_xor(before_prev, next);
        delete to_delete;
        // uwaga, brak aktualizacji listy
    }
}
// inicjalizowanie listy lub zerowanie listy
XorList *initialize_list() {
    XorList *temp = new XorList;
    temp->curr = nullptr;
    temp->prev = nullptr;
    temp->beg = nullptr;
    temp->end = nullptr;
    return temp;
}
XorList *initialize_list(XorList **xor_list) {
    (*xor_list)->curr = nullptr;
    (*xor_list)->prev = nullptr;
    (*xor_list)->beg = nullptr;
    (*xor_list)->end = nullptr;
    return (*xor_list);
}
// funkcje z zadania
void currual(XorList *xor_list) {
    if (is_empty(xor_list)) {
        printf("NULL\n");
        return;
    } else
        printf("%d\n", xor_list->curr->value);
}
void next(XorList *xor_list) {
    // warunki graniczne
    if (is_empty(xor_list)) {
        printf("NULL\n");
        return;
    }
    if (has_one_element(xor_list)) {
        currual(xor_list);
        return;
    }
    if (has_two_elements(xor_list)) {
        Node *temp = xor_list->curr;
        printf("%d\n", xor_list->prev->value);
        xor_list->curr = xor_list->prev;
        xor_list->prev = temp;
    }
    // normalna wersja
    else {
        Node *next = eval_next_adress(xor_list->curr, xor_list->prev);
        xor_list->prev = xor_list->curr;
        xor_list->curr = next;
        printf("%d\n", xor_list->curr->value);
    }
}
void prev(XorList *xor_list) {
    // warunki graniczne
    if (is_empty(xor_list)) {
        printf("NULL\n");
        return;
    }
    if (has_one_element(xor_list)) {
        currual(xor_list);
        return;
    }
    if (has_two_elements(xor_list)) {
        Node *temp = xor_list->curr;
        printf("%d\n", xor_list->prev->value);
        xor_list->curr = xor_list->prev;
        xor_list->prev = temp;
    } else {
        printf("%d\n", xor_list->prev->value);
        Node *next = xor_list->curr;
        xor_list->curr = xor_list->prev;
        xor_list->prev = eval_prev_adress(xor_list->curr, next);
    }
}
void add_beg(XorList *xor_list, int n) {
    Node *stary_beg = xor_list->beg;
    if (is_empty(xor_list)) {
        xor_list->beg = initialize_node(n, nullptr, nullptr);
        xor_list->curr = xor_list->beg;
        xor_list->end = xor_list->beg;
    } else if (has_one_element(xor_list)) {
        xor_list->beg = initialize_node(n, nullptr, nullptr);
        xor_list->prev = xor_list->beg;
    } else {
        Node *nowy = add_reg(&xor_list, &xor_list->beg, &xor_list->end, n);
        xor_list->beg = nowy;
        // jezeli curr byl pierwszym elementem, to musimy tutaj
        // zmienic prev, tak zeby nowy beg byl prevem dla curr
        if (stary_beg == xor_list->curr)
            xor_list->prev = xor_list->beg;
    }
}
void add_end(XorList *xor_list, int n) {
    if (is_empty(xor_list)) {
        xor_list->beg = initialize_node(n, nullptr, nullptr);
        xor_list->curr = xor_list->beg;
        xor_list->end = xor_list->beg;
    } else if (has_one_element(xor_list)) {
        xor_list->end = initialize_node(n, nullptr, nullptr);
        xor_list->prev = xor_list->beg;
    } else {
        Node *nowy = add_reg(&xor_list, &xor_list->beg, &xor_list->end, n);
        xor_list->end = nowy;
        // jezeli curr byl pierwszym elementem, to musimy tutaj
        // zmienic prev, tak zeby nowy beg byl prevem dla curr
        if (xor_list->beg == xor_list->curr)
            xor_list->prev = xor_list->end;
    }
}
void add_curr(XorList *xor_list, int n) {
    if (is_empty(xor_list)) {
        xor_list->beg = initialize_node(n, nullptr, nullptr);
        xor_list->end = xor_list->beg;
        xor_list->curr = xor_list->beg;
    } else if (has_one_element(xor_list)) {
        xor_list->prev = initialize_node(n, nullptr, nullptr);
        xor_list->beg = xor_list->prev;
    } else {
        Node *nowy_prev =
            add_reg(&xor_list, &xor_list->curr, &xor_list->prev, n);
        xor_list->prev = nowy_prev;
        if (xor_list->curr == xor_list->beg)
            xor_list->beg = nowy_prev;
    }
}
void del_beg(XorList *xor_list) {
    if (is_empty(xor_list)) {
        return;
    } else if (has_one_element(xor_list)) {
        delete xor_list->beg;
        xor_list = initialize_list(&xor_list);
    } else {
        Node *second = eval_next_adress(xor_list->beg, xor_list->end);
        del(&xor_list, xor_list->beg, &xor_list->end);
        // uaktualnienie listy
        if (xor_list->curr == xor_list->beg) {
            xor_list->curr = second;
        } else if (xor_list->prev == xor_list->beg) {
            xor_list->prev = second;
        }
        xor_list->beg = second;
    }
}
void del_end(XorList *xor_list) {
    if (is_empty(xor_list)) {
        return;
    } else if (has_one_element(xor_list)) {
        delete xor_list->end;
        xor_list = initialize_list(&xor_list);
    } else if (has_two_elements(xor_list)) {
        delete xor_list->end;
        xor_list->curr = xor_list->prev;
        xor_list->beg = xor_list->prev;
        xor_list->end = xor_list->prev;
        xor_list->prev = nullptr;
    } else {
        Node *second_to_last = eval_prev_adress(xor_list->end, xor_list->beg);
        Node *third_to_last = eval_prev_adress(second_to_last, xor_list->end);
        del(&xor_list, xor_list->end, &xor_list->beg);
        // uaktualnienie listy
        if (xor_list->curr == xor_list->end) {
            xor_list->curr = second_to_last;
            xor_list->prev = third_to_last;
        } else if (xor_list->prev == xor_list->end) {
            xor_list->prev = second_to_last;
        }
        xor_list->end = second_to_last;
    }
}
void del_val(XorList *xor_list, int n) {
    if (is_empty(xor_list)) {
        return;
    } else if (has_one_element(xor_list)) {
        if (xor_list->beg->value == n) {
            delete xor_list->beg;
            xor_list = initialize_list(&xor_list);
        }

    } else {
        Node *cursor = xor_list->beg;
        Node *prev_cursor = xor_list->end;
        Node *next_cursor = eval_next_adress(cursor, prev_cursor);
        Node *after_next_cursor = eval_next_adress(next_cursor, cursor);
        do {
            if (cursor->value == n) {
                del(&xor_list, cursor, &prev_cursor);
                if (cursor == xor_list->end)
                    xor_list->end = prev_cursor;
                else if (cursor == xor_list->beg) {
                    xor_list->beg = next_cursor;
                } else if (cursor == xor_list->curr)
                    xor_list->curr = next_cursor;
                else if (cursor == xor_list->prev)
                    xor_list->prev = prev_cursor;
                cursor = next_cursor;
            } else {
                prev_cursor = cursor;
                cursor = next_cursor;
            }
            next_cursor = after_next_cursor;
            after_next_cursor = eval_next_adress(next_cursor, cursor);
        } while (cursor != xor_list->end);

        if (cursor->value == n) {
            del(&xor_list, cursor, &prev_cursor);
            if (cursor == xor_list->end)
                xor_list->end = prev_cursor;
            else if (cursor == xor_list->beg) {
                xor_list->beg = next_cursor;
            } else if (cursor == xor_list->curr)
                xor_list->curr = next_cursor;
            else if (cursor == xor_list->prev)
                xor_list->prev = prev_cursor;
        }
    }
}
void del_curr(XorList *xor_list) {
    if (is_empty(xor_list)) {
        return;
    } else if (has_one_element(xor_list)) {
        delete xor_list->curr;
        xor_list = initialize_list(&xor_list);
    } else if (has_two_elements(xor_list)) {
        delete xor_list->curr;
        xor_list->curr = xor_list->prev;
        xor_list->beg = xor_list->prev;
        xor_list->end = xor_list->prev;
        xor_list->prev = nullptr;
    } else {
        Node *next = eval_next_adress(xor_list->curr, xor_list->prev);
        Node *prev_prev = eval_prev_adress(xor_list->prev, xor_list->curr);
        del(&xor_list, xor_list->curr, &xor_list->prev);
        // uaktualnienie listy
        if (xor_list->beg == xor_list->curr) {
            xor_list->beg = next;
        } else if (xor_list->end == xor_list->curr) {
            xor_list->end = xor_list->prev;
        }
        xor_list->curr = xor_list->prev;
        xor_list->prev = prev_prev;
    }
}
void print_forward(XorList *xor_list) {
    if (is_empty(xor_list)) {
        printf("NULL\n");
        return;
    } else if (has_one_element(xor_list)) {
        printf("%d\n", xor_list->beg->value);
        // cout << xor_list->beg->value << endl;
        return;
    } else if (has_two_elements(xor_list)) {
        printf("%d %d\n", xor_list->beg->value, xor_list->end->value);
        // cout << xor_list->beg->value << " ";
        // cout << xor_list->end->value << endl;
        return;
    } else {
        Node *cursor = xor_list->beg;
        Node *next_cursor = eval_next_adress(cursor, xor_list->end);
        do {
            Node *after_next_cursor = eval_next_adress(next_cursor, cursor);
            printf("%d ", cursor->value);
            // cout << cursor->value << " ";
            cursor = next_cursor;
            next_cursor = after_next_cursor;
        } while (cursor != xor_list->beg);
        printf("\n");
    }
}
void print_backward(XorList *xor_list) {
    if (is_empty(xor_list)) {
        printf("NULL\n");
        return;
    } else if (has_one_element(xor_list)) {
        printf("%d\n", xor_list->beg->value);
        // cout << xor_list->beg->value << endl;
        return;
    } else if (has_two_elements(xor_list)) {
        printf("%d %d\n", xor_list->end->value, xor_list->beg->value);
        // cout << xor_list->end->value << " ";
        // cout << xor_list->beg->value << endl;
        return;
    } else {
        Node *cursor = xor_list->end;
        Node *prev_cursor = eval_prev_adress(cursor, xor_list->beg);
        do {
            Node *before_prev_cursor = eval_prev_adress(prev_cursor, cursor);
            printf("%d ", cursor->value);
            // cout << cursor->value << " ";
            cursor = prev_cursor;
            prev_cursor = before_prev_cursor;
        } while (cursor != xor_list->end);
        printf("\n");
        // cout << endl;
    }
}
void delete_all(XorList *xor_list) {
    if (is_empty(xor_list)) {
        return;
    } else if (has_one_element(xor_list)) {
        if (xor_list->beg->value) {
            delete xor_list->beg;
            xor_list = initialize_list(&xor_list);
        }

    } else {
        Node *cursor = xor_list->beg;
        Node *prev_cursor = xor_list->end;
        Node *next_cursor = eval_next_adress(cursor, prev_cursor);
        Node *after_next_cursor = eval_next_adress(next_cursor, cursor);
        do {
            del(&xor_list, cursor, &prev_cursor);
            if (cursor == xor_list->end)
                xor_list->end = prev_cursor;
            else if (cursor == xor_list->beg) {
                xor_list->beg = next_cursor;
            } else if (cursor == xor_list->curr)
                xor_list->curr = next_cursor;
            else if (cursor == xor_list->prev)
                xor_list->prev = prev_cursor;
            cursor = next_cursor;
            next_cursor = after_next_cursor;
            after_next_cursor = eval_next_adress(next_cursor, cursor);
        } while (cursor != xor_list->end);
        del(&xor_list, cursor, &prev_cursor);
        if (cursor == xor_list->end)
            xor_list->end = prev_cursor;
        else if (cursor == xor_list->beg) {
            xor_list->beg = next_cursor;
        } else if (cursor == xor_list->curr)
            xor_list->curr = next_cursor;
        else if (cursor == xor_list->prev)
            xor_list->prev = prev_cursor;
    }
}
