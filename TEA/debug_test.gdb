target remote :1234
break _start
break main
break tea_encrypt_opt
break tea_decrypt_opt
layout regs
continue
monitor quit
quit