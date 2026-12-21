# Tk memory model

Current: arena allocation. Linux native programs bump-allocate from
a 256 MB arena; memory is not freed during a run and is reclaimed by
the OS at exit. Long-running programs will grow. Arena reset/free
and scope-exit reclamation are future work.
