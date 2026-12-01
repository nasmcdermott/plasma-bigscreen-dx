# Watch-Next Feed fixtures (consumer side)

The **canonical** fixture set is owned by the producer (Nuvio HTPC) and lives in its repo:

    /run/media/nostoid/L/projects/nuvio-sports-test/docs/watch-next/examples/
    (spec: docs/watch-next-spec.md, schema: docs/watch-next/schema-v1.json)

The consumer parser is tested against those directly (copy them into a scratch
`$XDG_STATE_HOME/watch-next/` drop directory).

`bigscreen-extra.json` here is a Bigscreen-side extra the canonical set does not
cover: cross-feed dedup on the same portable id with different engagement
times, and local-file artwork (the `file://` path the homescreen row will see
when a producer ships artwork on disk).

## same-series-both-kinds.json

Regression fixture for dedup per (series, kind) (spec §5 amendment, commit 0e8f2d8).
Same series appears as `next` + `continue` (both must survive) plus an older
duplicate `continue` card sharing the same portable ids (must be deduped).
Verify with the drop-dir dump harness:
`XDG_STATE_HOME=<dir-with-this-file> ./dump` → expect 2 cards, kinds next+continue.
