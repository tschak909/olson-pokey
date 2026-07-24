        .export _vbi
        .import _immediateVBI

        XITVBV = $E462

        .proc _vbi

        pha
        txa
        pha
        tya
        pha

        jsr _immediateVBI

        pla
        tay
        pla
        tax
        pla

        jmp XITVBV      ; continue normal OS VBI

        .endproc
