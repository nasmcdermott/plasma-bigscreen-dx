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
