#pragma once
#include <stdbool.h>
#include "esp_http_server.h"

/* Sends the Lucaudio setup page when the request comes from a soft AP client.
 * Returns true if the response was sent. */
bool lucaudio_ap_portal_serve(httpd_req_t *req);
