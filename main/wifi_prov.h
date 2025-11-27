#ifndef WIFI_PROV_H
#define WIFI_PROV_H
#include "esp_event.h"

void wifi_prov_init();
char *event_to_str(esp_event_base_t event_base, int32_t event_id);

#endif // WIFI_PROV_H