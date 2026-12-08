
#include "sdcard.h"
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include "bsp/storage.h"
#include "esp_err.h"
#include "esp_log.h"

static const char* TAG = "sd_card_setup";

#define READ_BUFFER_SIZE 64

char selectedRomFilename[256] = {0};

// The BSP owns the SD card: bsp_device_initialize() takes the LDO that
// powers it, so mount the card through the BSP storage API.
esp_err_t registerSdCard() {
    ESP_LOGI(TAG, "Mounting SD card");
    esp_err_t ret = bsp_storage_mount_advanced(BSP_STORAGE_TYPE_SDCARD, SD_CARD_MOUNT_POINT, 5, false);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to mount SD card: %s", esp_err_to_name(ret));
        return ret;
    }

    ESP_LOGI(TAG, "SD card initialized");

    return ESP_OK;
}

char* osd_getromdata() {
    char* romdata;

    // Open the file
    printf("Reading rom from %s\n", selectedRomFilename);
    FILE* rom      = fopen(selectedRomFilename, "r");
    long  fileSize = -1;
    if (!rom) {
        printf("Could not read %s\n", selectedRomFilename);
        return NULL;
    }

    // First figure out how large the file is
    fseek(rom, 0L, SEEK_END);
    fileSize = ftell(rom);
    rewind(rom);

    // Allocate RAM for the ROM data
    romdata = (char*)malloc(fileSize);

    // Copy the file contents into EEPROM memory
    // Since the P4 has much more memory, we are not going to bother and just read to RAM
    fread(romdata, 1, fileSize, rom);
    fclose(rom);
    ESP_LOGI(TAG, "Initialized. ROM@%p size: %ld kb", romdata, fileSize / 1024);

    return (char*)romdata;
}