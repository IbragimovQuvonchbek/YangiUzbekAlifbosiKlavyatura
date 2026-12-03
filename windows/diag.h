#pragma once
// Faqat tashxis yig'ilishida (-DUZ_DIAG=ON): hodisa nomlari va xato kodlari
// %TEMP%\uzbek-new-diag.log ga yoziladi. Yozilgan belgilar HECH QACHON yozilmaydi.
#ifdef UZ_DIAG
void uz_log(const char *format, ...);
#define UZ_LOG(...) uz_log(__VA_ARGS__)
#else
#define UZ_LOG(...) ((void)0)
#endif
