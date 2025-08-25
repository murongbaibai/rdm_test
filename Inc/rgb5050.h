#ifndef RGB5050_H
#define RGB5050_H

#define RGB5050_BIT0 10
#define RGB5050_BIT1 40

#define RGB5050_NUM 2
#define RGB_BUF_SIZE (24*RGB5050_NUM + 100)

void rgb5050_init(void);
void rgb5050_set(uint8_t num, uint8_t r, uint8_t g, uint8_t b);
void rgb5050_task_handle(void);

#endif
