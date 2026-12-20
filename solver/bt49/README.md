# External inputs, geometry and attribution

Satchit Seth, [The 4x4x4 Cube Can Be Solved in 50 Block Turns](https://doi.org/10.5281/zenodo.25182569),
v1.0, 14 December 2026, §§4–8. Use the [revised source and
verification bundle](https://github.com/rawcache/gn4x4/tree/ede374f48e0bb4963eb4aec4aebf6c094d097a7d/bt/bt50).
The code is MIT. The paper, move conventions, tables and release
data are credited to Satchit Seth under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/).
The [56-key file](tail/junction_keys56.json) is an unchanged copy
of the stage-3 JSON. Its SHA-256 is
`5d4cf7522143643e75900e16aa9e7ae542b717b3139b89cf4f0408df37d51196`.
The programs here derive geometric actions from coordinates, reuse
the attributed slot and move order and produce new words, price
histograms and residual counts. See [the cut proof](../eight/README.md)
for the use of double exchanges and [the two-stage comparison](../transfer/CONVENTIONS.md)
for Byun, Chen, Rokicki, Kuznetsov and Lv.

## Reproduce the list calculation

The BQTM calculation on the depth-ten list needs one upstream data
archive, a move table and Vladislav Kuznetsov's MIT-licensed
`full_orbit_index.cpp` as distributed in the pinned bundle. Run
`sh verify_quarter_turns.sh list` from the root to retrieve only
these dependencies into temporary storage, check their SHA-256
values, and replay the calculation. The data archive is about
259 MiB. No account, token or payment is needed. The external
program is compiled only after checking the checksum. The list
audit recovers the two intermediate files in [the digest list](../ten/hashes.sha256)
locally. It gives no evidence that the published list is complete
beyond the coverage premise stated in [the main note](../../QUARTER-TURNS.md).

If a local copy is available, specify its absolute paths instead.
For the optional extra comparison with the upstream implementation,
obtain the complete checkout as follows.

```sh
work=$(mktemp -d)
git clone https://github.com/rawcache/gn4x4.git "$work/gn"
git -C "$work/gn" checkout --detach ede374f48e0bb4963eb4aec4aebf6c094d097a7d
bt="$work/gn/bt/bt50"
curl -fL https://github.com/rawcache/gn4x4/releases/download/bt50-v1.0/bt50_zenodo_v1.tar -o "$work/data.tar"
(cd "$bt" && sha256sum -c --quiet RELEASE_MANIFEST.sha256)
sh verify_quarter_turns.sh list "$bt" "$work/data.tar"
(cd "$bt" && THREADS=2 bash verify_bt50_quick.sh)
sh solver/quarters/verify.sh "$bt/out/s3coord"
sh solver/eight/verify.sh "$bt"
```

The audited tar digest agreed with the DOI metadata in the
[DataCite record](https://api.datacite.org/dois/10.5281/zenodo.25182569).
All 66 original tar files matched the supplied archive manifest.
The direct Zenodo request returned HTTP 403 during the audit. The
GitHub archive was used. The quick replay and these checks do not
establish the complete first-stage distance or terminal coverage.
The original large searches remain external.
