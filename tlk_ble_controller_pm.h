/********************************************************************************************************
 * @file    tlk_ble_controller_pm.h
 *
 * @brief   BLE controller power-management API (public, self-contained).
 *
 *          The controller does not enter low-power itself. It reports how long
 *          the link layer can stay idle; arranging the core sleep is the
 *          responsibility of the upper layer, which then calls
 *          tlk_ble_ll_pm_resume() to let the controller recover.
 *
 *          This header only contains plain declarations so it can be shipped
 *          with the packaged (prebuilt) controller library; include it instead
 *          of the internal stack/ll/tlk_ble_controller_ll_pm.h.
 *
 *******************************************************************************************************/
#ifndef TLK_BLE_CONTROLLER_PM_H_
#define TLK_BLE_CONTROLLER_PM_H_

#include <stdint.h>

/**
 * @brief Application wake-up low-power callback.
 */
typedef void (*pm_appWakeupLowPower_callback_t)(int);

/**
 * @brief Report how long the BLE task can stay idle.
 *
 * @param[out] idle_us  available idle time in microseconds (may be NULL).
 * @return              1 when the controller is idle and the window is usable,
 *                      0 otherwise.
 */
int tlk_ble_ll_pm_get_idle_time(uint32_t *idle_us);

/**
 * @brief Notify the controller that the system woke up from an idle period.
 *
 * @param[in] slept_ticks  system-timer ticks actually spent idle.
 */
void tlk_ble_ll_pm_resume(uint32_t slept_ticks);

/**
 * @brief Manually set the ACL peripheral latency.
 */
void tlk_ble_pm_setManualLatency(uint16_t latency);

/**
 * @brief Get the last programmed wake-up system tick.
 */
uint32_t tlk_ble_pm_getWakeupSystemTick(void);

/**
 * @brief Configure an application-level low-power wake-up.
 */
void tlk_ble_pm_setAppWakeupLowPower(uint32_t wakeup_tick, uint8_t enable);

/**
 * @brief Register the application low-power wake-up callback.
 */
void tlk_ble_pm_registerAppWakeupLowPowerCb(pm_appWakeupLowPower_callback_t cb);

#endif /* TLK_BLE_CONTROLLER_PM_H_ */
