#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <errno.h>

ssize_t write_bytes (int fd, unsigned char* bytes, unsigned int length)
{
  // Write the bytes
  ssize_t bytes_written = write(fd, bytes, length);
    
  if (bytes_written == length)
    {
      printf("Successfully wrote %d bytes: ", length);
      for (int i = 0; i < length; i++)
	{
	  printf("0x%02x ", bytes[i]);
	}
      printf("\n");
    }
  else
    {
      perror("Error writing to serial port");
    }

}

ssize_t read_byte (int fd, unsigned char* byte)
{
  ssize_t bytes_read = read(fd, byte, 1);
  
  if (bytes_read > 0)
    {
      printf("Received byte: 0x%02X (%d)\n", *byte, *byte);
    }
  else if (bytes_read == 0)
    {
      printf("Timeout - no data received\n");
    }
  else
    {
      perror("Error reading from serial port");
    }
  
}

int main() {
  int serial_fd;
  struct termios tty;
  unsigned char byte;
  ssize_t bytes_read;

  // Open serial port
  serial_fd = open("/dev/ttyACM0", O_RDWR | O_NOCTTY);
  if (serial_fd < 0) {
    perror("Error opening serial port");
    return -1;
  }

  // Get current serial port settings
  if (tcgetattr(serial_fd, &tty) != 0) {
    perror("Error getting serial attributes");
    close(serial_fd);
    return -1;
  }

  // Configure serial port
  cfsetospeed(&tty, B115200);  // Set baud rate
  cfsetispeed(&tty, B115200);

  tty.c_cflag &= ~PARENB;    // No parity
  tty.c_cflag &= ~CSTOPB;    // 1 stop bit
  tty.c_cflag &= ~CSIZE;     // Clear data size bits
  tty.c_cflag |= CS8;        // 8 data bits
  tty.c_cflag &= ~CRTSCTS;   // No hardware flow control
  tty.c_cflag |= CREAD | CLOCAL; // Enable reading, ignore modem controls

  tty.c_lflag &= ~ICANON;    // Disable canonical mode
  tty.c_lflag &= ~ECHO;      // Disable echo
  tty.c_lflag &= ~ECHOE;     // Disable erasure
  tty.c_lflag &= ~ECHONL;    // Disable new-line echo
  tty.c_lflag &= ~ISIG;      // Disable interpretation of INTR, QUIT and SUSP

  tty.c_iflag &= ~(IXON | IXOFF | IXANY); // Turn off software flow ctrl
  tty.c_iflag &= ~(IGNBRK|BRKINT|PARMRK|ISTRIP|INLCR|IGNCR|ICRNL);

  tty.c_oflag &= ~OPOST;     // Prevent special interpretation of output bytes
  tty.c_oflag &= ~ONLCR;     // Prevent conversion of newline to carriage return/line feed

  // Set timeout for blocking read
  tty.c_cc[VTIME] = 10;      // Wait for up to 1s (10 deciseconds)
  tty.c_cc[VMIN] = 1;        // Block until 1 character is received

  // Apply the configuration
  if (tcsetattr(serial_fd, TCSANOW, &tty) != 0) {
    perror("Error setting serial attributes");
    close(serial_fd);
    return -1;
  }

  // The bytes you want to send
  unsigned char data_1[] = {0xfe, 0xed, 0x00, 0x19, 0x01, 0x2c};
  unsigned char data_2[] = {0xfe, 0xed, 0x01, 0x19, 0x01, 0x2c};
  unsigned int data_length = sizeof(data_1);

  while (1)
    {
      write_bytes(serial_fd, data_1, data_length);
  
      while (byte != 0xC0)
	{
	  // Read a single byte
	  read_byte(serial_fd, &byte);
	  
	}
      byte = 0;
      
      write_bytes(serial_fd, data_2, data_length);

      while (byte != 0xC0)
	{
	  // Read a single byte
	  read_byte(serial_fd, &byte);
	  
	}
      byte = 0;
    }


  close(serial_fd);
  return 0;
}
