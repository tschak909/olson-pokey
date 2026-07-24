        .export _setDeferredVBI

        .import _vbi

        SETVBV  = $E45C

        .proc _setDeferredVBI: near

        lda #7          ; Deferred VBI
        ldy #<_vbi
        ldx #>_vbi
        jsr SETVBV

        rts
        .endproc
