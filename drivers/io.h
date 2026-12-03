#ifndef INCLUDE_IO_H
#define INCLUDE_IO_H

#include "type.h"

u8int  inb(u16int port);
void   outb(u16int port, u8int data);
void   outw(u16int port, u16int data);
void   outl(u16int port, u32int value);

#endif