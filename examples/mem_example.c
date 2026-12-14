#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define VICLIB_IMPLEMENTATION
#include "../lib/viclib.h"

typedef struct tree_node tree_node;
struct tree_node {
    int someData;
    tree_node *left;
    tree_node *right;
};

// Test for the memory_arena api
int main()
{
    size_t Size = 1024*1024;
    void *mem = malloc(Size);
    mem_zero(mem, Size);

    printf("memory start: %p\n", mem);
    memory_arena arena;
    ArenaInit(&arena, Size, mem);
    size_t originalSize = ArenaGetRemaining(&arena);
    printf("total arena size: %d\n", (int)originalSize);

    PushStruct(&arena, int);
    int *some_ptr = PushStruct(&arena, int);
    // it's a big struct so alignment shouldn't affect this
    VL_Assert((u8*)some_ptr - (u8*)mem == sizeof(int));
    VL_Assert(ArenaGetRemaining(&arena) == Size - 2*sizeof(int));

    // second parameter is if the func should clear the mem to zero
    ArenaClear(&arena, true);
    VL_Assert(arena.used == 0);

    scratch_arena scratch = ArenaBeginScratch(&arena);
    memory_arena *tempArena = scratch.arena;

    tree_node StartNode = {0};
    tree_node *CurrNode = &StartNode;
    for(int i = 0; i < 1024; i++)
    {
        switch(i%4) {
            case 0: {
                if(!CurrNode->left) {
                    CurrNode->left = PushStruct(tempArena, tree_node, .Alignment = 4);
                }
                CurrNode->left->someData = i;
            } break;
            case 1: {
                if(!CurrNode->right) {
                    CurrNode->right = PushStruct(tempArena, tree_node, 4);
                }
                CurrNode->right->someData = i;
            } break;
            case 2: {
                if(!CurrNode->left) {
                    CurrNode->left = PushStruct(tempArena, tree_node);
                }
                CurrNode = CurrNode->left;
            } break;
            case 3: {
                if(!CurrNode->right) {
                    CurrNode->right = PushStruct(tempArena, tree_node);
                }
                CurrNode = CurrNode->right;
            } break;
        }
    }

    printf("remaining size: %d\n", (int)ArenaGetRemaining(&arena));

    // second parameter is if the func should clear the mem to zero
    ArenaEndScratch(scratch, true);

    size_t endSize = ArenaGetRemaining(&arena);
    printf("remaining size after scratch ended: %d\n", (int)endSize);
    VL_Assert(originalSize == endSize);

    free(mem);

    return 0;
}