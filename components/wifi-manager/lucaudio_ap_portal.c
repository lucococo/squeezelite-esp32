/*
 * Lucaudio: lightweight Wi-Fi setup page served to clients of the soft AP.
 * The page (lucaudio/ap_setup.html) only uses the existing JSON API:
 * /scan.json, /ap.json, /connect.json and /status.json.
 */
#include "sdkconfig.h"
#ifdef CONFIG_LUCAUDIO_AP_PORTAL
#include <string.h>
#include "esp_http_server.h"
#include "esp_log.h"
#include "tcpip_adapter.h"
#include "lwip/sockets.h"
#include "lucaudio_ap_portal.h"

static const char TAG[] = "lucaudio_portal";

extern const uint8_t ap_setup_html_start[] asm("_binary_ap_setup_html_start");
extern const uint8_t ap_setup_html_end[] asm("_binary_ap_setup_html_end");

/* true when the request arrived on the soft AP interface */
static bool request_is_on_ap(httpd_req_t *req) {
	if (!tcpip_adapter_is_netif_up(TCPIP_ADAPTER_IF_AP)) return false;
	tcpip_adapter_ip_info_t ip_info;
	if (tcpip_adapter_get_ip_info(TCPIP_ADAPTER_IF_AP, &ip_info) != ESP_OK) return false;

	int s = httpd_req_to_sockfd(req);
	if (s < 0) return false;
	struct sockaddr_storage addr;
	socklen_t len = sizeof(addr);
	if (lwip_getsockname(s, (struct sockaddr *)&addr, &len) < 0) return false;

	uint32_t local = 0;
	if (addr.ss_family == AF_INET6) {
		/* IPv4-mapped IPv6 address: ::ffff:a.b.c.d */
		local = ((struct sockaddr_in6 *)&addr)->sin6_addr.un.u32_addr[3];
	} else if (addr.ss_family == AF_INET) {
		local = ((struct sockaddr_in *)&addr)->sin_addr.s_addr;
	}
	return local == ip_info.ip.addr;
}

/* ?full=1 forces the full web UI */
static bool full_ui_requested(httpd_req_t *req) {
	char query[32];
	if (httpd_req_get_url_query_str(req, query, sizeof(query)) != ESP_OK) return false;
	return strstr(query, "full") != NULL;
}

bool lucaudio_ap_portal_serve(httpd_req_t *req) {
	if (full_ui_requested(req) || !request_is_on_ap(req)) return false;
	ESP_LOGD(TAG, "Serving Lucaudio setup page");
	httpd_resp_set_type(req, "text/html; charset=utf-8");
	httpd_resp_set_hdr(req, "Cache-Control", "no-store");
	httpd_resp_send(req, (const char *)ap_setup_html_start, ap_setup_html_end - ap_setup_html_start);
	return true;
}
#endif
