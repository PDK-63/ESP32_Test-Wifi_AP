// #include <stdio.h>
// #include <string.h>
// #include "app_config.h"

// #include "freertos/FreeRTOS.h"
// #include "freertos/task.h"
// #include "freertos/event_groups.h"
// #include "esp_system.h"
// #include "esp_mac.h"
// #include "esp_wifi.h"
// #include "esp_event.h"
// #include "esp_log.h"
// #include "nvs_flash.h"

// #include "lwip/err.h"
// #include "lwip/sys.h"
// #include "esp_smartconfig.h"
// #include "app_http_server.h"
// #include <inttypes.h>

// static char *TAG = "CONFIG_WIFI";
// static EventGroupHandle_t s_wifi_event_group;
// static const int WIFI_CONNECTED_BIT = BIT0;
// static const int ESPTOUCH_DONE_BIT = BIT1;
// static const int HTTP_CONFIG_DONE  = BIT2;

// // provision_type_t provisition_type = PROVISION_SMARTCONFIG;            // da cau hinh xong smartconfig
// provision_type_t provisition_type = PROVISION_ACCESSPOINT;

// static void event_handler(void* arg, esp_event_base_t event_base,
//                                 int32_t event_id, void* event_data)
// {
//     if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_START) {
//         esp_wifi_connect();
//     } else if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_DISCONNECTED) {
//         esp_wifi_connect();
//         xEventGroupClearBits(s_wifi_event_group, WIFI_CONNECTED_BIT);
//     } else if (event_base == IP_EVENT && event_id == IP_EVENT_STA_GOT_IP) {
//         ip_event_got_ip_t* event = (ip_event_got_ip_t*) event_data;
//         ESP_LOGI(TAG, "got ip:" IPSTR, IP2STR(&event->ip_info.ip));
//         xEventGroupSetBits(s_wifi_event_group, WIFI_CONNECTED_BIT);
//     } 
//     if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_AP_STACONNECTED) {
//         wifi_event_ap_staconnected_t* event = (wifi_event_ap_staconnected_t*) event_data;
//         ESP_LOGI(TAG, "station "MACSTR" join, AID=%d",
//                 MAC2STR(event->mac), event->aid);
//     } else if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_AP_STADISCONNECTED) {
//         wifi_event_ap_stadisconnected_t* event = (wifi_event_ap_stadisconnected_t*) event_data;
//         ESP_LOGI(TAG, "station "MACSTR" leave, AID=%d",
//                  MAC2STR(event->mac), event->aid);
//     }
//     else if (event_base == SC_EVENT && event_id == SC_EVENT_SCAN_DONE) {
//         ESP_LOGI(TAG, "Scan done");
//     } else if (event_base == SC_EVENT && event_id == SC_EVENT_FOUND_CHANNEL) {
//         ESP_LOGI(TAG, "Found channel");
//     } else if (event_base == SC_EVENT && event_id == SC_EVENT_GOT_SSID_PSWD) {
//         ESP_LOGI(TAG, "Got SSID and password");

//         smartconfig_event_got_ssid_pswd_t *evt = (smartconfig_event_got_ssid_pswd_t *)event_data;
//         wifi_config_t wifi_config;
//         uint8_t ssid[33] = { 0 };
//         uint8_t password[65] = { 0 };

//         bzero(&wifi_config, sizeof(wifi_config_t));
//         memcpy(wifi_config.sta.ssid, evt->ssid, sizeof(wifi_config.sta.ssid));
//         memcpy(wifi_config.sta.password, evt->password, sizeof(wifi_config.sta.password));
//         wifi_config.sta.bssid_set = evt->bssid_set;
//         if (wifi_config.sta.bssid_set == true) {
//             memcpy(wifi_config.sta.bssid, evt->bssid, sizeof(wifi_config.sta.bssid));
//         }

//         memcpy(ssid, evt->ssid, sizeof(evt->ssid));
//         memcpy(password, evt->password, sizeof(evt->password));
//         ESP_LOGI(TAG, "SSID:%s", ssid);
//         ESP_LOGI(TAG, "PASSWORD:%s", password);
      
//         ESP_ERROR_CHECK( esp_wifi_disconnect() );
//         ESP_ERROR_CHECK( esp_wifi_set_config(WIFI_IF_STA, &wifi_config) );
//         esp_wifi_connect();
//     } else if (event_base == SC_EVENT && event_id == SC_EVENT_SEND_ACK_DONE) {
//         xEventGroupSetBits(s_wifi_event_group, ESPTOUCH_DONE_BIT);
//     }
// }

// bool is_provisioned(){
//     bool provisioned = false;
//     esp_netif_create_default_wifi_sta();
//     esp_netif_create_default_wifi_ap();

//     wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
//     ESP_ERROR_CHECK(esp_wifi_init(&cfg));
//     ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA) );
   
//     wifi_config_t wifi_config;
//     esp_wifi_get_config(WIFI_IF_STA, &wifi_config);

//     if(wifi_config.sta.ssid[0] != 0x00){
//         provisioned = true;
//     }
//     return provisioned;
// }

// void ap_start(void){
//     wifi_config_t wifi_config = {
//         .ap = {
//             .ssid = "Lewlew",
//             .ssid_len = strlen((char*)"Lewlew"),
//             .channel = 1,
//             .password = "123456789",
//             .max_connection = 4,            // chua toi da 4 ket noi
//             .authmode = WIFI_AUTH_WPA_WPA2_PSK,
//             .pmf_cfg = {
//                     .required = false,
//             },
//         },
//     };
//     if (wifi_config.ap.password[0] == 0) {
//         wifi_config.ap.authmode = WIFI_AUTH_OPEN;
//     }

//     ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_AP));
//     ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_AP, &wifi_config));
//     ESP_ERROR_CHECK(esp_wifi_start());
// }

// char ssid[33] = {0};
// char password[65] = {0};

// void http_post_data_callback(char* buf, int len){
//     //ssid / pass
//     printf("%s \n", buf);
//     char *pt = strtok(buf, "/");
//     printf("ssid: %s \n", pt);
//     strcpy(ssid, pt);
//     pt = strtok(NULL, "/");
//     printf("pass: %s \n", pt);
//     strcpy(password, pt);
//     xEventGroupSetBits(s_wifi_event_group, HTTP_CONFIG_DONE);
// }

// void app_config(void){
//     ESP_ERROR_CHECK( esp_event_handler_register(WIFI_EVENT, ESP_EVENT_ANY_ID, &event_handler, NULL) );
//     ESP_ERROR_CHECK( esp_event_handler_register(IP_EVENT, IP_EVENT_STA_GOT_IP, &event_handler, NULL) );
//     ESP_ERROR_CHECK( esp_event_handler_register(SC_EVENT, ESP_EVENT_ANY_ID, &event_handler, NULL) );

//     s_wifi_event_group = xEventGroupCreate();

//     bool provisioned = is_provisioned();
//     if(!provisioned){
//         if(provisition_type == PROVISION_SMARTCONFIG){
//             ESP_ERROR_CHECK(esp_wifi_start());
            
//             ESP_ERROR_CHECK( esp_smartconfig_set_type(SC_TYPE_ESPTOUCH) );
//             smartconfig_start_config_t cfg = SMARTCONFIG_START_CONFIG_DEFAULT();
//             ESP_ERROR_CHECK( esp_smartconfig_start(&cfg) );
//             xEventGroupWaitBits(s_wifi_event_group, ESPTOUCH_DONE_BIT, false, true, portMAX_DELAY);
            
//             esp_smartconfig_stop();
   
//         }
//         else if(provisition_type == PROVISION_ACCESSPOINT){
//             ap_start();
//             app_http_server_start();
//             app_http_server_post_set_callback(http_post_data_callback);
//             xEventGroupWaitBits(s_wifi_event_group, HTTP_CONFIG_DONE, false, true, portMAX_DELAY);

//             //Conver station mode and connect to router
//             app_http_server_stop();
//             wifi_config_t wifi_config;
//             bzero(&wifi_config, sizeof(wifi_config_t));
//             memcpy(wifi_config.sta.ssid, ssid, strlen(ssid));
//             memcpy(wifi_config.sta.password, password, strlen(password));
           
//             wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
//             ESP_ERROR_CHECK(esp_wifi_init(&cfg));
//             ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
//             ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_STA, &wifi_config));
//             ESP_ERROR_CHECK(esp_wifi_start());
//         }
//     }
//     else{
//         ESP_ERROR_CHECK(esp_wifi_start());
//     }
//     xEventGroupWaitBits(s_wifi_event_group, WIFI_CONNECTED_BIT, false, true, portMAX_DELAY);
//     ESP_LOGI(TAG, "Wifi connected");
// }

// app_config.c  (ESP-IDF 4.4+ / 5.x)
// Flow: Boot -> check provisioned (STA config) -> if not, start AP+HTTP portal -> receive ssid/pass -> switch to STA and connect

#include <stdio.h>
#include <string.h>
#include <inttypes.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/event_groups.h"

#include "esp_log.h"
#include "esp_err.h"
#include "esp_event.h"
#include "esp_system.h"
#include "nvs_flash.h"
#include "esp_netif.h"
#include "esp_wifi.h"

#include "app_http_server.h"
#include "app_config.h"

static const char *TAG = "CONFIG_WIFI";

/* Event bits */
static EventGroupHandle_t s_wifi_event_group;
static const int WIFI_CONNECTED_BIT = BIT0;
static const int HTTP_CONFIG_DONE   = BIT1;

/* Provision type (you set this) */
provision_type_t provisition_type = PROVISION_ACCESSPOINT;

/* Received from portal */
static char s_ssid[33]     = {0};
static char s_password[65] = {0};

static bool is_provisioned(void);

/* -------------------- Wi-Fi Event Handler -------------------- */
static void wifi_event_handler(void *arg, esp_event_base_t event_base,
                               int32_t event_id, void *event_data)
{
    if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_START) {
        ESP_LOGI(TAG, "STA_START -> esp_wifi_connect()");
        esp_wifi_connect();
        return;
    }

    if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_DISCONNECTED) {
        wifi_event_sta_disconnected_t *d = (wifi_event_sta_disconnected_t *)event_data;
        ESP_LOGW(TAG, "STA_DISCONNECTED reason=%d, reconnecting...", d->reason);

        xEventGroupClearBits(s_wifi_event_group, WIFI_CONNECTED_BIT);
        esp_wifi_connect();
        return;
    }

    if (event_base == IP_EVENT && event_id == IP_EVENT_STA_GOT_IP) {
        ip_event_got_ip_t *e = (ip_event_got_ip_t *)event_data;
        ESP_LOGI(TAG, "GOT_IP: " IPSTR, IP2STR(&e->ip_info.ip));
        xEventGroupSetBits(s_wifi_event_group, WIFI_CONNECTED_BIT);
        return;
    }

    if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_AP_STACONNECTED) {
        wifi_event_ap_staconnected_t *e = (wifi_event_ap_staconnected_t *)event_data;
        ESP_LOGI(TAG, "AP client leave: %02x:%02x:%02x:%02x:%02x:%02x AID=%d",
         e->mac[0], e->mac[1], e->mac[2],
         e->mac[3], e->mac[4], e->mac[5],
         e->aid);
        return;
    }

    if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_AP_STADISCONNECTED) {
        wifi_event_ap_stadisconnected_t *e = (wifi_event_ap_stadisconnected_t *)event_data;
       ESP_LOGI(TAG, "AP client leave: %02x:%02x:%02x:%02x:%02x:%02x AID=%d",
         e->mac[0], e->mac[1], e->mac[2],
         e->mac[3], e->mac[4], e->mac[5],
         e->aid);
        return;
    }
}

/* -------------------- Portal POST callback -------------------- */
/*
   Expect payload: "ssid/pass"
   Note: buf must be a *valid C-string* (null-terminated) when this callback is called.
*/
static void http_post_data_callback(char *buf, int len)
{
    (void)len;

    ESP_LOGI(TAG, "Portal POST: %s", buf);

    // Split "ssid/pass"
    char *ssid = strtok(buf, "/");
    char *pass = strtok(NULL, "/");

    if (!ssid || !pass) {
        ESP_LOGW(TAG, "Invalid POST format. Expect ssid/pass");
        return;
    }

    // Copy safely
    strlcpy(s_ssid, ssid, sizeof(s_ssid));
    strlcpy(s_password, pass, sizeof(s_password));

    ESP_LOGI(TAG, "Parsed SSID='%s'", s_ssid);
    ESP_LOGI(TAG, "Parsed PASS len=%d", (int)strlen(s_password));

    xEventGroupSetBits(s_wifi_event_group, HTTP_CONFIG_DONE);
}

/* -------------------- Start AP (portal) -------------------- */
static void start_portal_ap(void)
{
    wifi_config_t ap_cfg = {0};

    // AP settings
    const char *ap_ssid = "Lewlew";
    const char *ap_pass = "123456789"; // >= 8 chars for WPA2

    strlcpy((char *)ap_cfg.ap.ssid, ap_ssid, sizeof(ap_cfg.ap.ssid));
    ap_cfg.ap.ssid_len = strlen(ap_ssid);
    ap_cfg.ap.channel = 1;
    ap_cfg.ap.max_connection = 4;

    if (ap_pass && ap_pass[0]) {
        strlcpy((char *)ap_cfg.ap.password, ap_pass, sizeof(ap_cfg.ap.password));
        ap_cfg.ap.authmode = WIFI_AUTH_WPA2_PSK;        // keep simple WPA2
    } else {
        ap_cfg.ap.authmode = WIFI_AUTH_OPEN;
    }

    // PMF: don't require
    ap_cfg.ap.pmf_cfg.capable = true;
    ap_cfg.ap.pmf_cfg.required = false;

    ESP_ERROR_CHECK(esp_wifi_stop());
    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_AP));
    ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_AP, &ap_cfg));
    ESP_ERROR_CHECK(esp_wifi_start());

    ESP_LOGI(TAG, "Portal AP started. SSID='%s'", ap_ssid);
}

/* -------------------- Switch to STA and connect -------------------- */
static void switch_to_sta_and_connect(const char *ssid, const char *pass)
{
    wifi_config_t sta_cfg = {0};

    // Fill STA config
    strlcpy((char *)sta_cfg.sta.ssid, ssid, sizeof(sta_cfg.sta.ssid));
    strlcpy((char *)sta_cfg.sta.password, pass, sizeof(sta_cfg.sta.password));

    // Optional: reduce surprises with PMF
    sta_cfg.sta.pmf_cfg.capable = true;
    sta_cfg.sta.pmf_cfg.required = false;

    ESP_LOGI(TAG, "Switching to STA. Connecting to SSID='%s' ...", ssid);

    ESP_ERROR_CHECK(esp_wifi_stop());
    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
    ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_STA, &sta_cfg));
    ESP_ERROR_CHECK(esp_wifi_start());
    // STA_START event will call esp_wifi_connect()
}

/* -------------------- Provision check (read-only) -------------------- */
static bool is_provisioned(void)
{
    wifi_config_t sta_cfg = {0};
    esp_err_t err = esp_wifi_get_config(WIFI_IF_STA, &sta_cfg);
    if (err != ESP_OK) {
        ESP_LOGW(TAG, "esp_wifi_get_config failed: %s", esp_err_to_name(err));
        return false;
    }
    return sta_cfg.sta.ssid[0] != 0x00;
}

/* -------------------- Public entry -------------------- */
void app_config(void)
{
    /* NVS (if not already done elsewhere) */
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ESP_ERROR_CHECK(nvs_flash_init());
    }

    /* Netif + event loop */
    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());

    /* Create default netifs for STA/AP once */
    esp_netif_create_default_wifi_sta();
    esp_netif_create_default_wifi_ap();

    /* Wi-Fi init once */
    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_wifi_init(&cfg));

    /* Event group */
    s_wifi_event_group = xEventGroupCreate();

    /* Register handlers */
    ESP_ERROR_CHECK(esp_event_handler_register(WIFI_EVENT, ESP_EVENT_ANY_ID, &wifi_event_handler, NULL));
    ESP_ERROR_CHECK(esp_event_handler_register(IP_EVENT, IP_EVENT_STA_GOT_IP, &wifi_event_handler, NULL));

    bool provisioned = is_provisioned();
    ESP_LOGI(TAG, "Provisioned: %s", provisioned ? "YES" : "NO");

    if (!provisioned) {
        if (provisition_type == PROVISION_ACCESSPOINT) {

            /* Start portal AP + HTTP */
            start_portal_ap();

            app_http_server_start();
            app_http_server_post_set_callback(http_post_data_callback);

            /* Wait for portal to provide ssid/pass */
            ESP_LOGI(TAG, "Waiting HTTP_CONFIG_DONE ...");
            xEventGroupWaitBits(s_wifi_event_group, HTTP_CONFIG_DONE, pdTRUE, pdTRUE, portMAX_DELAY);

            /* Stop HTTP, switch to STA and connect */
            app_http_server_stop();
            switch_to_sta_and_connect(s_ssid, s_password);

        } else {
            // If you still want SmartConfig, implement separately (but keep init once).
            ESP_LOGW(TAG, "SmartConfig not implemented in this rewritten block.");
        }
    } else {
        /* Already have saved STA config */
        ESP_ERROR_CHECK(esp_wifi_stop());
        ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
        ESP_ERROR_CHECK(esp_wifi_start());  // STA_START will connect
    }

    /* Wait connected */
    ESP_LOGI(TAG, "Waiting WIFI_CONNECTED_BIT ...");
    xEventGroupWaitBits(s_wifi_event_group, WIFI_CONNECTED_BIT, pdFALSE, pdTRUE, portMAX_DELAY);
    ESP_LOGI(TAG, "Wifi connected!");
}

