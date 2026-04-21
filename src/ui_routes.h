/*
 * Web UI Routes
 *
 * Compressed Size Summary:
 * ui_app_immutable_assets_css: 25,144 bytes
 * ui_html: 4,332 bytes
 * ui_app_immutable_entry_js: 65,159 bytes
 * ui_app_immutable_nodes_js: 590 bytes
 * ui_svg: 456 bytes
 * Total: 95,681 bytes
 */

#pragma once

#include <ESPAsyncWebServer.h>
#include "ui_app_immutable_assets_css.h"
#include "ui_html.h"
#include "ui_app_immutable_entry_js.h"
#include "ui_app_immutable_nodes_js.h"
#include "ui_svg.h"

inline void setupRoutes(AsyncWebServer* server) {
    server->on("/app/immutable/assets/internal.BieM-44V.css", HTTP_GET, serveAppImmutableAssetsInternalBieM_44VCss);
    server->on("/app/immutable/assets/start.BieM-44V.css", HTTP_GET, serveAppImmutableAssetsStartBieM_44VCss);
    server->on("/app/immutable/entry/app.CRmSOmQ_.js", HTTP_GET, serveAppImmutableEntryAppCRmSOmQJs);
    server->on("/app/immutable/entry/start.CXe_tv4S.js", HTTP_GET, serveAppImmutableEntryStartCXeTv4SJs);
    server->on("/app/immutable/nodes/0.BGCILQxn.js", HTTP_GET, serveAppImmutableNodes_0BgcilQxnJs);
    server->on("/app/immutable/nodes/1.pp3XjEBG.js", HTTP_GET, serveAppImmutableNodes_1Pp3XjEbgJs);
    server->on("/app/immutable/nodes/2.DyNLulm0.js", HTTP_GET, serveAppImmutableNodes_2DyNLulm0Js);
    server->on("/app/immutable/nodes/3.xjBMb1GZ.js", HTTP_GET, serveAppImmutableNodes_3XjBMb1GzJs);
    server->on("/app/immutable/nodes/4.DGC2Cgun.js", HTTP_GET, serveAppImmutableNodes_4Dgc2CgunJs);
    server->on("/app/immutable/nodes/5.DLz8ddJ1.js", HTTP_GET, serveAppImmutableNodes_5DLz8ddJ1Js);
    server->on("/app/immutable/nodes/6.B12oNuGQ.js", HTTP_GET, serveAppImmutableNodes_6B12oNuGqJs);
    server->on("/app/immutable/nodes/7.BkxbRydd.js", HTTP_GET, serveAppImmutableNodes_7BkxbRyddJs);
    server->on("/favicon.svg", HTTP_GET, serveFaviconSvg);
    // HTML routes
    server->on("/devices", HTTP_GET, serveDevicesHtml);
    server->on("/devices.html", HTTP_GET, serveDevicesHtml);
    server->on("/fingerprints", HTTP_GET, serveFingerprintsHtml);
    server->on("/fingerprints.html", HTTP_GET, serveFingerprintsHtml);
    server->on("/hardware", HTTP_GET, serveHardwareHtml);
    server->on("/hardware.html", HTTP_GET, serveHardwareHtml);
    server->on("/", HTTP_GET, serveIndexHtml);
    server->on("/network", HTTP_GET, serveNetworkHtml);
    server->on("/network.html", HTTP_GET, serveNetworkHtml);
    server->on("/settings", HTTP_GET, serveSettingsHtml);
    server->on("/settings.html", HTTP_GET, serveSettingsHtml);
}
