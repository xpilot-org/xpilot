install:
	mkfontdir
	xset fp rehash

mono:	XPfont.mono.scf XPfont.mono.bdf
	-compress XPfont.mono.bdf

XPfont.mono.scf:	XPfont.mono.snf
	compress XPfont.mono.snf
	mv XPfont.mono.snf.Z XPfont.mono.scf

XPfont.mono.snf:	XPfont.mono.bdf
	bdftosnf XPfont.mono.bdf > XPfont.mono.snf

XPfont.mono.bdf:
	xbmtobdf -name xpfont.mono XPfont.mono/*.xbm > XPfont.mono.bdf

prop:	XPfont.prop.scf XPfont.prop.bdf
	-compress XPfont.prop.bdf

XPfont.prop.scf:	XPfont.prop.snf
	compress XPfont.prop.snf
	mv XPfont.prop.snf.Z XPfont.prop.scf

XPfont.prop.snf:	XPfont.prop.bdf
	bdftosnf XPfont.prop.bdf > XPfont.prop.snf

XPfont.prop.bdf:
	xbmtobdf -name xpfont.prop XPfont.prop/*.xbm > XPfont.prop.bdf

map-5:	map-5.bdf.Z
	zcat map-5.bdf.Z | bdftosnf > map-5.snf
	compress map-5.snf
	mv map-5.snf.Z map-5.scf

map-7:	map-7.bdf.Z
	zcat map-7.bdf.Z | bdftosnf > map-7.snf
	compress map-7.snf
	mv map-7.snf.Z map-7.scf

map-9:	map-9.bdf.Z
	zcat map-9.bdf.Z | bdftosnf > map-9.snf
	compress map-9.snf
	mv map-9.snf.Z map-9.scf
