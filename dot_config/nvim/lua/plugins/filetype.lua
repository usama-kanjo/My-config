return {
	{
		"nvim-treesitter/nvim-treesitter",
		init = function()
			vim.filetype.add({
				extension = {
					mdx = "mdx",
				},
				pattern = {
					[".env*"] = "dotenv",
				},
			})
			vim.treesitter.language.register("markdown", "mdx")
			vim.treesitter.language.register("bash", "dotenv")
		end,
	},
}
