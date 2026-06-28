SUBDIRS = src tests
dist_doc_DATA = README.md COPYING CONTRIBUTING.md AUTHORS INSTALL
EXTRA_DIST = .nomenclature.toml tests/fixtures

install-data-hook:
	$(MKDIR_P) $(DESTDIR)$(datadir)/man/man1
	$(INSTALL_DATA) $(top_srcdir)/docs/nomenclature.1 \
		$(DESTDIR)$(datadir)/man/man1/nomenclature.1
