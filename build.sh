#!/bin/sh

. ./project.sh || { echo "Failed to source project.sh"; exit 1; }

simplebuild() {
  rm -rf $BUILD
  mkdir -p $BUILD_DEBUG
  if [ -z "$REQUIRED_LIBS" ]; then
    gcc $SRC_C/main.c $SRC_C/cookies.c -o $BUILD_DEBUG/$PRJ
  else 
    gcc $SRC_C/main.c $SRC_C/cookies.c -o $BUILD_DEBUG/$PRJ `pkg-config --cflags --libs $REQUIRED_LIBS`
  fi
  if [ -f $BUILD_DEBUG/$PRJ ]; then
    printf "The program compiled successfully. Please run by typing $BUILD_DEBUG/$PRJ\n"
  fi
}

simpleclean() {
  echo "Cleaning up generated files ...."
  rm -rf autom4te.cache
  rm -f aclocal.m4
  rm -rf compile
  rm -rf configure~
  rm -f configure
  rm -f config.log
  rm -f config.status
  rm -rf depcomp
  rm -rf install-sh
  rm -f Makefile.in
  rm -rf depcomp
  rm -f Makefile
  rm -f Makefile.am
  rm -rf missing

  if [ ! -z "$SRC_C" ]; then
    rm -rf $SRC_C/.deps
    rm -rf $SRC_C/Makefile.am
    rm -rf $SRC_C/.dirstamp
    rm -rf $SRC_C/*.o
    rm -f $SRC_C/Makefile.in
  fi
  if [ ! -z $PRJ ]; then 
    rm -rf $PRJ
  fi
  rm -rf build

  # Remove target directory if it exists
  if [ -d "$BUILD" ]; then
      echo "Removing target directory..."
      rm -rf $BUILD
  fi

  echo "Cleanup completed."
}

gnumake() {
  autoreconf --install
  
  $(pwd)/configure
  make
  if [ -f ./$PRJ ]; then 
    mkdir -p $BUILD_DEBUG
    mv $PRJ $BUILD_DEBUG
    if [ -f $BUILD_DEBUG/$PRJ ]; then
      printf "The program compiled successfully. Please run by typing $BUILD_DEBUG/$PRJ\n"
    fi
  fi
}

gradlemake() {
  gradle build
}

antbuild() {
  ant build
}

main() {
  if [ -z "$1" ] || [ "$1" = "build" ]; then 
    simplebuild
  elif [ "clean" = "$1" ]; then
    simpleclean
  elif [ "make" = "$1" ]; then
    gnumake
  elif [ "gradle" = "$1" ]; then
    gradlemake
  elif [ "ant" = "$1" ]; then
    antbuild
  fi
}

main "$1"