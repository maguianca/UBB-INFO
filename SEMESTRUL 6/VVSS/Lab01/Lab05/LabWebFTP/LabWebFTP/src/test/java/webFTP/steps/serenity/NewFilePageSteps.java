package webFTP.steps.serenity;

import net.thucydides.core.annotations.Step;
import webFTP.pages.NewFilePage;

public class NewFilePageSteps {

    NewFilePage newFilePage;

    @Step
    public void create_file(String name, String content) {
        newFilePage.enter_file_name(name);
        newFilePage.enter_file_content(content);
        newFilePage.click_save();
    }
}
