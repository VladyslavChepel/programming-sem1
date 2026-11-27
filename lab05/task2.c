#include <stdio.h>
#include <stdint.h>

#define CONFIG_BIT 14
#define LOCK_BIT 10
#define MODE_BIT 1
#define STATUS_BIT 26

void configure_register(uint32_t *reg);
int check_status_flag(const uint32_t *reg, uint8_t bit_pos);
void print_register(const uint32_t *reg);

int main(void)
{
    uint32_t reg = 0x0F0F0F0F;

    printf("До налаштування:\n");
    print_register(&reg);
    printf("Біт %d = %d\n", STATUS_BIT, check_status_flag(&reg, STATUS_BIT));

    configure_register(&reg);

    printf("Після налаштування:\n");
    print_register(&reg);
    printf("Біт %d = %d\n", STATUS_BIT, check_status_flag(&reg, STATUS_BIT));

    configure_register(NULL);
    printf("Виклик з NULL пропущено, програма працює далі\n");

    return 0;
}

void configure_register(uint32_t *reg)
{
    if (reg == NULL) {
        return;
    }

    *reg = *reg | (1u << CONFIG_BIT);
    *reg = *reg & ~(1u << LOCK_BIT);
    *reg = *reg ^ (1u << MODE_BIT);
}

int check_status_flag(const uint32_t *reg, uint8_t bit_pos)
{
    if (reg == NULL || bit_pos > 31) {
        return 0;
    }
    if (*reg & (1u << bit_pos)) {
        return 1;
    }
    return 0;
}

void print_register(const uint32_t *reg)
{
    for (int i = 31; i >= 0; i--) {
        printf("%u", (unsigned int)((*reg >> i) & 1u));
        if (i % 4 == 0) {
            printf(" ");
        }
    }
    printf("= 0x%08X\n", (unsigned int)*reg);
}
