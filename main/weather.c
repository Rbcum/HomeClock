#include "weather.h"
#include "cJSON.h"
#include "esp_http_client.h"
#include "esp_log.h"
#include "math.h"
#include <sys/param.h>

#define TAG "weather"

#define WEATHER_LAT "22.67431882112799"
#define WEATHER_LON "114.04994984764959"

#define WEATHER_ENDPOINT "http://api.open-meteo.com/v1/forecast"                    \
                         "?daily=weather_code,temperature_2m_min,temperature_2m_max" \
                         "&timezone=Asia/Singapore&timeformat=unixtime"

#define MAX_HTTP_OUTPUT_BUFFER 1024

esp_err_t _http_event_handler(esp_http_client_event_t *evt)
{
    static int output_len;

    switch (evt->event_id)
    {
    case HTTP_EVENT_ON_CONNECTED:
        ESP_LOGD(TAG, "HTTP_EVENT_ON_CONNECTED");
        break;
    case HTTP_EVENT_HEADER_SENT:
        ESP_LOGD(TAG, "HTTP_EVENT_HEADER_SENT");
        break;
    case HTTP_EVENT_ON_HEADER:
        break;
    case HTTP_EVENT_ON_DATA:
        ESP_LOGD(TAG, "HTTP_EVENT_ON_DATA, len=%d", evt->data_len);
        // If user_data buffer is configured, copy the response into the buffer
        int copy_len = 0;
        // The last byte in evt->user_data is kept for the NULL character in case of out-of-bound access.
        copy_len = MIN(evt->data_len, (MAX_HTTP_OUTPUT_BUFFER - output_len));
        if (copy_len)
        {
            memcpy(evt->user_data + output_len, evt->data, copy_len);
        }
        output_len += copy_len;
        break;
    case HTTP_EVENT_ON_FINISH:
        ESP_LOGD(TAG, "HTTP_EVENT_ON_FINISH");
        output_len = 0;
        break;
    case HTTP_EVENT_DISCONNECTED:
        ESP_LOGI(TAG, "HTTP_EVENT_DISCONNECTED");
        output_len = 0;
        break;
    case HTTP_EVENT_REDIRECT:
        ESP_LOGD(TAG, "HTTP_EVENT_REDIRECT");
        esp_http_client_set_redirection(evt->client);
        break;
    default:
        break;
    }
    return ESP_OK;
}

esp_err_t weather_api_http_get(char *response_buffer)
{
    // Build the full request URL
    char full_url[256];
    snprintf(full_url, sizeof(full_url),
             "%s&latitude=%s&longitude=%s",
             WEATHER_ENDPOINT,
             WEATHER_LAT,
             WEATHER_LON);

    ESP_LOGI(TAG, "Requesting URL: %s", full_url);

    esp_http_client_config_t config = {
        .url = full_url,
        .event_handler = _http_event_handler,
        .user_data = response_buffer,
    };

    esp_http_client_handle_t client = esp_http_client_init(&config);
    esp_err_t err = esp_http_client_perform(client);

    if (err == ESP_OK) {
        ESP_LOGI(TAG, "HTTPS Status = %d, content_length = %"PRId64,
                esp_http_client_get_status_code(client),
                esp_http_client_get_content_length(client));
    } else {
        ESP_LOGE(TAG, "Error perform http request %s", esp_err_to_name(err));
    }

    esp_http_client_cleanup(client);
    return err;
}

esp_err_t parse_weather_json(const char *buffer, weather_data *data)
{
    cJSON *root = cJSON_Parse(buffer);
    if (!root)
        return ESP_FAIL;

    cJSON *daily_obj = cJSON_GetObjectItemCaseSensitive(root, "daily");
    if (!daily_obj)
        return ESP_FAIL;

    cJSON *times_array = cJSON_GetObjectItemCaseSensitive(daily_obj, "time");
    cJSON *min_temps_array = cJSON_GetObjectItemCaseSensitive(daily_obj, "temperature_2m_min");
    cJSON *max_temps_array = cJSON_GetObjectItemCaseSensitive(daily_obj, "temperature_2m_max");
    cJSON *weather_code_array = cJSON_GetObjectItemCaseSensitive(daily_obj, "weather_code");

    if (!times_array || !min_temps_array || !max_temps_array || !weather_code_array ||
        !cJSON_IsArray(times_array) || !cJSON_IsArray(min_temps_array) ||
        !cJSON_IsArray(max_temps_array) || !cJSON_IsArray(weather_code_array))
    {
        return ESP_FAIL;
    }

    int array_size = cJSON_GetArraySize(times_array);
    if (array_size > WEATHER_SIZE)
    {
        array_size = WEATHER_SIZE;
    }

    for (int i = 0; i < array_size; i++)
    {
        cJSON *time_item = cJSON_GetArrayItem(times_array, i);
        cJSON *min_item = cJSON_GetArrayItem(min_temps_array, i);
        cJSON *max_item = cJSON_GetArrayItem(max_temps_array, i);
        cJSON *code_item = cJSON_GetArrayItem(weather_code_array, i);

        if (!time_item || !min_item || !max_item || !code_item)
        {
            break;
        }
        data->times[i] = (time_t)cJSON_GetNumberValue(time_item);
        data->min_temps[i] = (int)(cJSON_GetNumberValue(min_item) + 0.5);
        data->max_temps[i] = (int)(cJSON_GetNumberValue(max_item) + 0.5);
        data->codes[i] = (int)cJSON_GetNumberValue(code_item);
    }

    cJSON_Delete(root);
    return ESP_OK;
}

esp_err_t fetch_weather_data(weather_data *data)
{
    ESP_LOGI(TAG, "Fetching current weather data...");

    // Declare local_response_buffer with size (MAX_HTTP_OUTPUT_BUFFER + 1) to prevent out of bound access when
    // it is used by functions like strlen(). The buffer should only be used upto size MAX_HTTP_OUTPUT_BUFFER
    char response_buffer[MAX_HTTP_OUTPUT_BUFFER + 1] = {0};

    esp_err_t err = weather_api_http_get(response_buffer);
    if (err != ESP_OK)
        return err;
    return parse_weather_json(response_buffer, data);
}