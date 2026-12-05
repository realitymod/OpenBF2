# Writes pylib-2.7.18.zip. Run with the working directory at py-src-2.7.18/Lib.
#   -DLIST=<file listing the Lib-relative paths, one per line>  -DOUTPUT=<zip path>
# Entries get a fixed timestamp so the archive only changes when its contents do.
file(STRINGS "${LIST}" files)
file(REMOVE "${OUTPUT}")
file(ARCHIVE_CREATE OUTPUT "${OUTPUT}" PATHS ${files} FORMAT zip MTIME "20 Apr 2020 00:00:00 GMT")
