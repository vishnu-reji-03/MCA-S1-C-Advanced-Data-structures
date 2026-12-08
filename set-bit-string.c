#include <stdio.h>
#define UNIVERSE 16                 /* elements 0 .. 15 */
typedef unsigned int BitSet;        /* bit i is 1 if element i is in the set */
BitSet insertElement(BitSet s, int e) { return s | (1u << e); }
BitSet deleteElement(BitSet s, int e) { return s & ~(1u << e); }
int    isMember(BitSet s, int e)      { return (s >> e) & 1u; }
BitSet setUnion(BitSet a, BitSet b)   { return a | b; }
BitSet setIntersect(BitSet a, BitSet b) { return a & b; }
BitSet setDifference(BitSet a, BitSet b) { return a & ~b; }
BitSet setComplement(BitSet a)        { return ~a & ((1u << UNIVERSE) - 1); }
void showSet(const char *name, BitSet s)
{
    int i, first = 1;
    printf("%s bit string : ", name);
    for (i = UNIVERSE - 1; i >= 0; i--)
        printf("%u", isMember(s, i));
    printf("\n%s elements   : { ", name);
    for (i = 0; i < UNIVERSE; i++) {
        if (isMember(s, i)) {
            printf(first ? "%d" : ", %d", i);
            first = 0;
        }
    }
    printf(" }\n");
}
int main(void)
{
    BitSet sets[2] = {0, 0}, result;
    int choice, which, e;
    do {
        printf("\n--- SET MENU (universe 0-%d) ---\n", UNIVERSE - 1);
        printf("1. Insert element\n2. Delete element\n3. Check membership\n");
        printf("4. Union\n5. Intersection\n6. Difference (A - B)\n");
        printf("7. Complement of A\n8. Display sets\n9. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        switch (choice) {
        case 1:
        case 2:
        case 3:
            printf("Enter set (1 = A, 2 = B) and element: ");
            scanf("%d %d", &which, &e);
            if (which < 1 || which > 2 || e < 0 || e >= UNIVERSE) {
                printf("Invalid set or element\n");
                break;
            }
            if (choice == 1) {
                sets[which - 1] = insertElement(sets[which - 1], e);
                printf("%d inserted\n", e);
            } else if (choice == 2) {
                sets[which - 1] = deleteElement(sets[which - 1], e);
                printf("%d deleted\n", e);
            } else {
                printf("%d is %s set %c\n", e,
                       isMember(sets[which - 1], e) ? "a member of" : "not in",
                       which == 1 ? 'A' : 'B');
            }
            break;
            case 4:
                result = setUnion(sets[0], sets[1]);
                showSet("A U B", result);
                break;
            case 5:
                result = setIntersect(sets[0], sets[1]);
                showSet("A n B", result);
                break;
            case 6:
                result = setDifference(sets[0], sets[1]);
                showSet("A - B", result);
                break;
            case 7:
                result = setComplement(sets[0]);
                showSet("A'   ", result);
                break;
            case 8:
                showSet("A", sets[0]);
                showSet("B", sets[1]);
                break;
            case 9:
                printf("Exiting set menu\n");
                break;
            default:
                printf("Invalid choice\n");
            }
        } while (choice != 9);
        return 0;
}