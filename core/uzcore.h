#pragma once
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

/* juftlik mos kelsa yangi harf kodi, aks holda 0 */
uint32_t uz_match(uint32_t first, uint32_t second);

typedef enum { UZ_KEY_CHAR, UZ_KEY_ESCAPE, UZ_KEY_BACKSPACE,
               UZ_KEY_MODIFIER, UZ_KEY_OTHER } uz_key_kind;
typedef enum { UZ_NONE, UZ_SHOW, UZ_HIDE, UZ_REPLACE } uz_action;
typedef struct {
    uz_action action;
    int consumed;          /* 1: tugma ilovaga uzatilmaydi */
    uint32_t typed[2];     /* SHOW/REPLACE: almashtiriladigan juftlik */
    uint32_t replacement;  /* SHOW/REPLACE: yangi harf */
} uz_result;

typedef struct uz_session uz_session;
uz_session *uz_session_new(void);
void uz_session_free(uz_session *);
/* Ilovadagi kursor oldida turgan belgi (noma'lum bo'lsa 0). Faqat keyingi tugmaga amal qiladi. */
void uz_session_set_before(uz_session *, uint32_t codepoint);
/* Qabul qilish tugmasi (o'ng Shift): yakka bosib, yarim soniya ichida qo'yib yuborilsa
 * taklif qabul qilinadi (UZ_REPLACE). Bu tugma uz_session_key ga berilmaydi va ushlanmaydi.
 * Ctrl, Alt yoki Super bosib turilgan bo'lsa, chaqiruvchi accept_down ni chaqirmaydi. */
void uz_session_accept_down(uz_session *, uint64_t time_ms);
uz_result uz_session_accept_up(uz_session *, uint64_t time_ms);
uz_result uz_session_key(uz_session *, uz_key_kind, uint32_t codepoint, int command_modifier);
uz_result uz_session_reset(uz_session *);  /* HIDE, agar taklif ochiq bo'lsa */
int uz_session_pending(const uz_session *);   /* taklif ochiqmi */

#ifdef __cplusplus
}
#endif
