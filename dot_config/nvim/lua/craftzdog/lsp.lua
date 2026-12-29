local M = {}
local LazyvimUtil = require("lazyvim.util")

function M.toggleInlayHints()
	vim.lsp.inlay_hint.enable(not vim.lsp.inlay_hint.is_enabled())
end

function M.toggleAutoformat()
	LazyvimUtil.format.toggle()
end

function M.toggleDiagnostics()
	local enabled = not vim.diagnostic.config().virtual_text
	vim.diagnostic.config({
		virtual_text = enabled,
		signs = enabled,
		underline = enabled,
	})
	vim.notify("Diagnostics " .. (enabled and "enabled" or "disabled"))
end

return M