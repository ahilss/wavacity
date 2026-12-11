EXTRA_CONFIGURE_ARGS="--with-cpu=generic_fpu \
  --disable-components \
  --enable-libmpg123 \
  --enable-static \
  --disable-shared"

NACLPORTS_CFLAGS+=" -pthread"
NACLPORTS_LDFLAGS+=" -pthread"
