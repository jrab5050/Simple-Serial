#ifndef __SERIAL_H__
#define __SERIAL_H__

#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <errno.h>
#include <stdbool.h>

enum SerialDataSize
  {
    DATA_5B = 0,
    DATA_6B,
    DATA_7B,
    DATA_8B
  };

struct serial_config
{
  speed_t baud; 		/* See terabits.h for valid options */
  enum SerialDataSize data_size;	/* Serial word size */
  bool parity;			/* True for parity false for no parity */
  bool one_stop_bit;		/* True for one stop bit */
  bool hw_flow;			/* True for hardware flow control */
};

int initilize_serial (const char* port, tcflag_t flags);
int configure_serial (struct serial_config* s);
ssize_t write_bytes (unsigned char* bytes, unsigned int length);
ssize_t read_byte (unsigned char* byte);
void close_port();
#endif
