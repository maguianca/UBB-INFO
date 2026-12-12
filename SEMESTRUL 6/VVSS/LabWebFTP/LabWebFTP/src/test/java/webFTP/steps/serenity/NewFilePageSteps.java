package webFTP.steps.serenity;

import net.thucydides.core.annotations.Step;
import webFTP.pages.NewFilePage;

public class NewFilePageSteps {

    NewFilePage newFilePage;

    @Step
    public void enter_filename(String filename) {
        newFilePage.enter_filename(filename);
    }

    @Step
    public void enter_content(String content) {
        newFilePage.enter_content(content);
    }

    @Step
    public void click_save() {
        newFilePage.click_save();
    }

    @Step
    public void click_back() {
        newFilePage.click_back();
    }

    @Step
    public void create_new_file(String filename, String content) {
        enter_filename(filename);
        enter_content(content);
        click_save();
    }

    @Step
    public void create_new_file_and_return(String filename, String content) {
        enter_filename(filename);
        enter_content(content);
        click_save();
        click_back();
    }
}
