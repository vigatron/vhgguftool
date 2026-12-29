# Usage examples

```bash
# Show general model information and metadata
vhgguftool -model-file model.gguf -show-model-info -show-metadata-list

# Show all information in detail (model, metadata, tensors)
vhgguftool -model-file model.gguf -show-all

# Show tensor parameters only
vhgguftool -model-file model.gguf -show-tensors-list

# Extract a Meta Info value (e.g. the chat template, plain text)
vhgguftool -model-file model.gguf -cmd-extract-metadata \
    -param-meta-key tokenizer.chat_template -save-meta-file chat_template.txt

# Extract a binary Meta Info value (a license link, raw value bytes)
vhgguftool -model-file model.gguf -cmd-extract-metadata \
    -param-meta-key general.license.link -save-meta-file meta.bin

# Extract 4 layers of a tensor, starting from layer 3
vhgguftool -model-file model.gguf -cmd-extract-tensordata \
    -param-tensor-name blk.0.attn_norm.weight \
    -param-tensor-laynum 3 -param-tensor-laycnt 4 \
    -save-tensor-file dump3.bin

# Extract a whole tensor
vhgguftool -model-file model.gguf -cmd-extract-tensordata \
    -param-tensor-name token_embd.weight -param-tensor-laycnt 0 \
    -save-tensor-file token_embd.bin

# Show command list / program version
vhgguftool --help
vhgguftool --version
```