# Prebuilt Kernel, dtb and dtbo
> [!NOTE]
> I uses [my 4.19 ported kernel](https://github.com/TrashProvider/msm-4.19-a11q) (embled DTB inside kernel gz) \
> Along side with stock `dtb.img` and stock `dtbo.img`

> [!CAUTION]
> Do NOT try to put stock kernel there, it may causes bootloop smt smt blah blah

## Image info
- Latest stock `dtb.img`
- Latest stock `dtbo.img`
- My custom 4.19 kernel (embled DTB, why? ask scamsung, it cannot boot with custom DTBO) (built with `-a11q-nleloc-clean` suffix, as the name, it does not included KSU and NoMount (obvs, who would need that in twrp))
