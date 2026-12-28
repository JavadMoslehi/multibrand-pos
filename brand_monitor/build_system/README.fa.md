# ساخت PAX Monitor

برای شروع در ویندوز، فایل ZIP را در پوشه‌ای خالی استخراج کنید. در CMD وارد ریشهٔ پروژه شوید، جایی که `repo` و `brand_monitor` کنار هم هستند. از هر سه روش می‌توان برای ساخت همین برنامه استفاده کرد. خروجی هر روش در پوشهٔ خودش می‌ماند.

## پیش‌نیازها

- ساخت پایانه به SDK مدل Sxx از PaxPayPro2014، ابزارهای `arm-elf` نسخهٔ GCC 4.1.0، ابزار `elftobin` در PATH یا پوشهٔ ابزارهای SDK، و Windows Script Host نیاز دارد.
- برای NMAKE از Developer Command Prompt ویژوال استودیو استفاده کنید. در این مسیر Python، CMake و Meson لازم نیستند.
- برای دو روش دیگر Python 3.8 یا جدیدتر، Ninja و یکی از CMake نسخهٔ 3.21 به بالا یا Meson نسخهٔ 1.2 به بالا را نصب کنید. نسخهٔ Python باید با نسخهٔ Meson انتخابی سازگار باشد.

اگر محل SDK متفاوت است، قبل از ساخت مقدار `SDKDIRECTORY` را به مسیر مطلق نصب تغییر دهید. پیش‌فرض‌ها در این نسخه به شکل زیر هستند.

```bat
set "SDKDIRECTORY=C:\PaxPayPro2014"
set "POS_DEVICE=pax_monitor"
set "POS_SWITCH=ecd"
```

## ساخت و پاک‌سازی

برای هر بار ساخت، یکی از فرمان‌های زیر را اجرا کنید. در فایل batch ابتدا از `call` استفاده کنید.

```bat
brand_monitor\build_system\make\build.cmd Debug
brand_monitor\build_system\make\build.cmd Release
brand_monitor\build_system\cmake\build.cmd Debug
brand_monitor\build_system\cmake\build.cmd Release
brand_monitor\build_system\meson\build.cmd Debug
brand_monitor\build_system\meson\build.cmd Release
```

آرگومان دوم می‌تواند `build`، `clean` یا `rebuild` باشد. مقدار پیش‌فرض `build` است. اسکریپت NMAKE مانند نسخهٔ قبلی پیش از هر ساخت، خروجی همان پیکربندی را پاک می‌کند. CMake و Meson وابستگی‌های هدرها را با فایل‌های تولیدشده توسط GCC دنبال می‌کنند.

```bat
brand_monitor\build_system\cmake\build.cmd Debug clean
brand_monitor\build_system\meson\build.cmd Release rebuild
```

| روش | پوشهٔ Debug نسبت به همین راهنما | پوشهٔ Release |
|---|---|---|
| NMAKE | `make/out/Debug` | `make/out/Release` |
| CMake | `cmake/out/debug` | `cmake/out/release` |
| Meson | `meson/out/debug` | `meson/out/release` |

خروجی‌های پایانه شامل `PaxMonitor.elf`، `PaxMonitor.map`، `PaxMonitor.sys`، `PaxMonitor.dasm` و فایل نصب هستند. نام فایل نصب فعلی در Debug برابر `PaxMonitor(2.4.P001.013.D).bin` و در Release برابر `PaxMonitor(2.4.P001.013.R).bin` است. کامپایل Debug از `POS_DEBUG_FOLLOWUP=1` و Release از `RELEASE=1` استفاده می‌کند. تنظیم بهینه‌سازی هر دو مانند پروژهٔ اصلی `-Os` است.

## Visual Studio

فایل `brand_monitor/IDE_VS/PosApp.sln` را باز کنید. روش پیش‌فرض NMAKE است. برای تغییر روش، پیش از باز کردن Visual Studio از همان پنجرهٔ Developer Command Prompt متغیر `MonitorBuildSystem` را روی `cmake` یا `meson` تنظیم کنید. از خط فرمان هم می‌توانید فقط برای یک ساخت این مقدار را بدهید.

```bat
msbuild brand_monitor\IDE_VS\PosApp.sln /t:Rebuild /p:Configuration=Debug /p:Platform=Win32 /p:MonitorBuildSystem=cmake
```

ورودی قبلی `brand_monitor/monitor_platform/build.cmd` برای اسکریپت‌های قدیمی به NMAKE وصل است. اگر اسکریپت نصب خروجی را از `obj_Sxx_Debug` یا `obj_Sxx_Release` می‌خواند، مسیر آن را طبق جدول بالا تغییر دهید.

## اجرای مستقیم ابزارها

از پوشهٔ `brand_monitor/build_system/cmake` اجرا کنید.

```bat
cmake --preset debug
cmake --build --preset debug
```

از پوشهٔ `brand_monitor/build_system/meson` اجرا کنید.

```bat
meson setup out/debug . --cross-file cross-file.ini --buildtype debug
meson compile -C out/debug
```

برای Release مقدار `debug` را در هر دو فرمان روش انتخابی به `release` تغییر دهید. برای تعیین مسیر SDK هنگام پیکربندی از `-DPAX_SDK=...` در CMake یا `-Dsdk=...` در Meson استفاده کنید. پس از تغییر محیط SDK دوباره پیکربندی کنید.

## آزمون مستقل از پایانه

در لینوکس با GCC، GNU ld، Python، CMake، Meson و Ninja از ریشهٔ پروژه دستور زیر را اجرا کنید.

```sh
sh repo/tests/architecture/check_monitor_builds.sh
```

این آزمون در پوشهٔ موقت هر دو حالت را می‌سازد و فایل‌های حاصل از لینک جزئی دو روش را بایت‌به‌بایت مقایسه می‌کند. در نسخهٔ فعلی ۱۸۸ فایل مستقل از SDK بررسی می‌شوند. فایل `PaxMonitor-host.o` می‌تواند ارجاع‌های حل‌نشده داشته باشد و روی دستگاه قابل نصب نیست. برای اجرای تکی از presetهای `host-debug` و `host-release` در CMake یا گزینهٔ `-Dhost_check=true` در Meson بدون cross-file در پوشهٔ مجزا استفاده کنید.

## نگهداری

- پروفایل موجود `common/devices/pax_monitor.mk` تنظیمات Sxx، فایل startup، اسکریپت لینک و نوع بسته را تعیین می‌کند.
- تنظیمات GCC، ترتیب includeها، نسخه و کتابخانه‌ها در `common/toolchain.mk` قرار دارند. تنظیمات C89 و حالت freestanding برای HPS حفظ شده‌اند.
- هنگام افزودن سورس، نام آبجکت یکتا و جای آن را در `common/objects.mk` و دستور کامپایل را در `common/compile.mk` ثبت کنید. اگر پوشهٔ آبجکت جدید است، ساخت آن را به `make/rules.mk` اضافه کنید. فهرست و قواعد خاص سوئیچ در `repo/switches/<id>/target.mk` و `rules.mk` قرار می‌گیرند.
- NMAKE فایل‌های مشترک را مستقیماً می‌خواند. `common/plan.py` همان تعریف‌های ساده و قواعد تک‌دستوری را برای CMake و Meson می‌خواند. در فایل‌های مشترک از شرط و توابع اختصاصی NMAKE استفاده نکنید. CMake و Meson به‌ازای هر سورس دستور مجزا تولید می‌کنند و با ترتیب مشخص به لینک‌کنندهٔ PAX می‌دهند.
- هدرهای سازگار با C89 و نسخهٔ پردازش‌شدهٔ `CppInit.c` داخل پوشهٔ خروجی ساخته می‌شوند. فایل‌های اصلی SDK تغییر نمی‌کنند.
