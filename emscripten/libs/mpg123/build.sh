EXTRA_CONFIGURE_ARGS="--with-cpu=generic_fpu \
  --disable-components \
  --enable-libmpg123 \
  --enable-static \
  --disable-shared"

EMPORTS_LDFLAGS="${EMPORTS_LDFLAGS} -pthread"
