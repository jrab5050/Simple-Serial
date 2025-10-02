#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "serial.h"

int main() {
  int serial_fd;
  struct termios tty;
  unsigned char byte;
  ssize_t bytes_read;

  // Open serial port
  if (initilize_serial("/dev/ttyACM0", O_RDWR | O_NOCTTY) < 0) {
    perror("Error opening serial port");
    return -1;
  }


  struct serial_config s = {
    .baud = B115200,
    .parity = false,
    .one_stop_bit = true,
    .data_size = DATA_8B,
    .hw_flow = false
  };

  // Apply the configuration
  if (configure_serial(&s) != 0)
    {
      perror("Error setting serial attributes");
      return -1;
    }

  // The bytes you want to send
  unsigned char data_1[] = {0xfe, 0xed, 0x00, 0x19, 0x01, 0x2c};
  unsigned char data_2[] = {0xfe, 0xed, 0x01, 0x19, 0x01, 0x2c};
  unsigned int data_length = sizeof(data_1);

  while (1)
    {
      write_bytes(data_1, data_length);
  
      while (byte != 0xC0)
	{
	  // Read a single byte
	  read_byte(&byte);
	  
	}
      
      byte = 0;
      
      write_bytes(data_2, data_length);

      while (byte != 0xC0)
	{
	  // Read a single byte
	  read_byte(&byte);
	  
	}
      byte = 0;


    }
  close_port();


  return 0;
}
