#include "display.h"
#include "main.h"
#include <stddef.h>
#include <stdint.h>

#define SPI_TRANSMIT_TIMEOUT_MS 1000U
#define ST7789_SLPOUT           0x11U // Sleep Out
#define ST7789_INVON            0x21U // Display inversion on
#define ST7789_MADCTL           0x36U // Memory data address control
#define ST7789_MADCTL_DEFAULT   0x00U // RGB order
#define ST7789_COLMOD           0x3AU // Interface pixel format
#define ST7789_COLMOD_RGB565    0x55U // RGB565, 16bit
#define ST7789_CASET            0x2AU // Column Address Set
#define ST7789_RASET            0x2BU // Row Address Set
#define ST7789_RAMWR            0x2CU // Memory Write
#define ST7789_DISPON           0x29U // Display On

static SPI_HandleTypeDef *hspi_handle;
static uint8_t row_buffer[DISPLAY_WIDTH * 2U]; // 2 bytes per pixel

static void display_select(void)
{
  HAL_GPIO_WritePin(DISP_CS_GPIO_Port, DISP_CS_Pin, GPIO_PIN_RESET);
}

static void display_unselect(void)
{
  HAL_GPIO_WritePin(DISP_CS_GPIO_Port, DISP_CS_Pin, GPIO_PIN_SET);
}

static void display_dc_command(void)
{
  HAL_GPIO_WritePin(DISP_DC_GPIO_Port, DISP_DC_Pin, GPIO_PIN_RESET);
}

static void display_dc_data(void)
{
  HAL_GPIO_WritePin(DISP_DC_GPIO_Port, DISP_DC_Pin, GPIO_PIN_SET);
}

static bool display_write_command(const uint8_t cmd)
{
  display_select();
  display_dc_command();
  bool result = HAL_SPI_Transmit(hspi_handle, &cmd, sizeof(cmd), SPI_TRANSMIT_TIMEOUT_MS) == HAL_OK;
  display_unselect();
  return result;
}

static bool display_write_data(const uint8_t *buff, size_t buff_size)
{
  display_select();
  display_dc_data();

  bool result = true;
  while (buff_size > 0U)
  {
    uint16_t batch_size = buff_size > UINT16_MAX ? UINT16_MAX : (uint16_t)buff_size;
    result = HAL_SPI_Transmit(hspi_handle, buff, batch_size, SPI_TRANSMIT_TIMEOUT_MS) == HAL_OK;
    if (!result)
    {
      break;
    }
    buff += batch_size;
    buff_size -= batch_size;
  }

  display_unselect();
  return result;
}

static bool display_set_window(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1)
{
  if (!display_write_command(ST7789_CASET))
  {
    return false;
  }
  uint8_t columns[] = {(uint8_t)(x0 >> 8), (uint8_t)(x0 & 0xFF), (uint8_t)(x1 >> 8), (uint8_t)(x1 & 0xFF)};
  if (!display_write_data(columns, sizeof(columns)))
  {
    return false;
  }

  if (!display_write_command(ST7789_RASET))
  {
    return false;
  }
  uint8_t rows[] = {(uint8_t)(y0 >> 8), (uint8_t)(y0 & 0xFF), (uint8_t)(y1 >> 8), (uint8_t)(y1 & 0xFF)};
  if (!display_write_data(rows, sizeof(rows)))
  {
    return false;
  }

  return true;
}

static void display_reset(void)
{
  HAL_GPIO_WritePin(DISP_RST_GPIO_Port, DISP_RST_Pin, GPIO_PIN_RESET);
  HAL_Delay(10U);
  HAL_GPIO_WritePin(DISP_RST_GPIO_Port, DISP_RST_Pin, GPIO_PIN_SET);
  HAL_Delay(120U);
}

bool display_init(SPI_HandleTypeDef *hspi)
{
  if (hspi == NULL)
  {
    return false;
  }
  hspi_handle = hspi;
  display_reset();

  // Leave Sleep In (the state after reset)
  if (!display_write_command(ST7789_SLPOUT))
  {
    return false;
  }
  HAL_Delay(5U);

  const uint8_t colmod = ST7789_COLMOD_RGB565;
  if (!display_write_command(ST7789_COLMOD) || !display_write_data(&colmod, sizeof(colmod)))
  {
    return false;
  }

  const uint8_t madctl = ST7789_MADCTL_DEFAULT;
  if (!display_write_command(ST7789_MADCTL) || !display_write_data(&madctl, sizeof(madctl)))
  {
    return false;
  }

  return display_write_command(ST7789_INVON);
}

bool display_fill(uint16_t color)
{
  if (hspi_handle == NULL)
  {
    return false;
  }
  uint8_t high_byte = (uint8_t)(color >> 8);
  uint8_t low_byte = (uint8_t)(color & 0xFF);
  for (size_t i = 0; i < DISPLAY_WIDTH; i++)
  {
    row_buffer[2U * i] = high_byte;
    row_buffer[2U * i + 1] = low_byte;
  }

  if (!display_set_window(0U, 0U, DISPLAY_WIDTH - 1U, DISPLAY_HEIGHT - 1U))
  {
    return false;
  }

  if (!display_write_command(ST7789_RAMWR))
  {
    return false;
  }

  for (size_t i = 0; i < DISPLAY_HEIGHT; i++)
  {
    if (!display_write_data(row_buffer, sizeof(row_buffer)))
    {
      return false;
    }
  }

  return true;
}

bool display_on(void)
{
  if (hspi_handle == NULL)
  {
    return false;
  }
  return display_write_command(ST7789_DISPON);
}
